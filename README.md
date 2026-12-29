# UDP_Forward_Proxy
Implementação de um proxy forward UDP que recebe datagramas, verifica seus tamanhos e encaminha ao servidor de destino apenas aqueles que não correspondem a um tamanho predefinido. Projeto desenvolvido para compreender, na prática, o funcionamento de mecanismos de filtragem de pacotes utilizados em firewalls.

## Componentes
- **sender**: envia um datagrama UDP para o proxy.
- **proxy**: recebe datagramas, descarta os que têm o tamanho configurado e encaminha o restante ao destino.
- **receiver**: recebe e exibe os datagramas encaminhados.

## Compilação
```
make
```
Gera os executáveis `proxy`, `receiver` e `sender`. Use `make clean` para removê-los.

## Uso
```
./proxy <proxy_port> <dest_ip> <dest_port> <discard_size>
./receiver <port>
./sender <proxy_ip> <proxy_port> <message>
```

## Exemplo
```
./receiver 6000
./proxy 5000 127.0.0.1 6000 5
./sender 127.0.0.1 5000 hello     # 5 bytes, descartado
./sender 127.0.0.1 5000 network   # 7 bytes, encaminhado
```
