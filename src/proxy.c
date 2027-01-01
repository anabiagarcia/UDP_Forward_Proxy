#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    setvbuf(stdout, NULL, _IOLBF, 0);   // log por linha mesmo quando redirecionado

    //conta o nome do programa + os 4 argumentos = 5
    if (argc != 5) {
        fprintf(stderr, "Usage: %s <proxy_port> <dest_ip> <dest_port> <discard_size>\n", argv[0]);
        return 1;
    }

    int proxy_port = atoi(argv[1]);
    char *dest_ip = argv[2];
    int dest_port = atoi(argv[3]);
    int discard_size = atoi(argv[4]);

    if (proxy_port <= 0 || proxy_port > 65535 || dest_port <= 0 || dest_port > 65535) {
        fprintf(stderr, "Ports must be between 1 and 65535\n");
        return 1;
    }

    // SOCK_DGRAM = UDP
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in local_addr;
    memset(&local_addr, 0, sizeof(local_addr));
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = htons(proxy_port);   // porta em network byte order
    local_addr.sin_addr.s_addr = INADDR_ANY;   // escuta em qualquer interface

    // reserva a porta local para este socket
    if (bind(sockfd, (struct sockaddr *)&local_addr, sizeof(local_addr)) < 0) {
        perror("bind");
        close(sockfd);
        return 1;
    }

    // destino é fixo, monta a struct uma vez só
    struct sockaddr_in dest_addr;
    memset(&dest_addr, 0, sizeof(dest_addr));
    dest_addr.sin_family = AF_INET;
    dest_addr.sin_port = htons(dest_port);

    // converte o IP de texto para os 4 bytes que o socket espera
    if (inet_pton(AF_INET, dest_ip, &dest_addr.sin_addr) != 1) {
        fprintf(stderr, "Invalid destination IP: %s\n", dest_ip);
        close(sockfd);
        return 1;
    }

    printf("Proxy listening on port %d, forwarding to %s:%d, discarding %d-byte datagrams\n",
           proxy_port, dest_ip, dest_port, discard_size);

    char buffer[65507];   // maior payload possivel em UDP
    struct sockaddr_in src_addr;
    socklen_t src_len = sizeof(src_addr);

    while (1) {
        ssize_t n = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                             (struct sockaddr *)&src_addr, &src_len);
        if (n < 0) {
            perror("recvfrom");
            continue;
        }

        char src_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &src_addr.sin_addr, src_ip, sizeof(src_ip));
        int src_port = ntohs(src_addr.sin_port);

        printf("Received %zd bytes from %s:%d - ", n, src_ip, src_port);

        if (n == discard_size) {
            printf("DISCARDED\n");
        } else {
            sendto(sockfd, buffer, n, 0,
                   (struct sockaddr *)&dest_addr, sizeof(dest_addr));
            printf("FORWARDED to %s:%d\n", dest_ip, dest_port);
        }
    }

    close(sockfd);
    return 0;
}
