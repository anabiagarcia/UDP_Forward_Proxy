#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <proxy_ip> <proxy_port> <message>\n", argv[0]);
        return 1;
    }

    char *proxy_ip = argv[1];
    int proxy_port = atoi(argv[2]);
    char *message = argv[3];

    if (proxy_port <= 0 || proxy_port > 65535) {
        fprintf(stderr, "Port must be between 1 and 65535\n");
        return 1;
    }

    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // destino do sender e o proxy, nao o receiver
    struct sockaddr_in proxy_addr;
    memset(&proxy_addr, 0, sizeof(proxy_addr));
    proxy_addr.sin_family = AF_INET;
    proxy_addr.sin_port = htons(proxy_port);

    if (inet_pton(AF_INET, proxy_ip, &proxy_addr.sin_addr) != 1) {
        fprintf(stderr, "Invalid proxy IP: %s\n", proxy_ip);
        close(sockfd);
        return 1;
    }

    size_t len = strlen(message);
    ssize_t sent = sendto(sockfd, message, len, 0,
                          (struct sockaddr *)&proxy_addr, sizeof(proxy_addr));
    if (sent < 0) {
        perror("sendto");
        close(sockfd);
        return 1;
    }

    printf("Sent %zd bytes to %s:%d\n", sent, proxy_ip, proxy_port);

    close(sockfd);
    return 0;
}
