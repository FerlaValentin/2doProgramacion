#include <stdio.h>
#include <stdlib.h>
#include <winsock.h>
#include "struct_udp.h"

#pragma comment(lib, "Ws2_32.lib")

int main(int argc, char** argv) {
  WSADATA wsa;
  SOCKET sock;

  struct packet pkt;
  struct sockaddr_in ip;
  char buffer[1024];
  int ip_size = sizeof(ip);
  int id_cliente = 0;

  WSAStartup(MAKEWORD(2, 0), &wsa);
  sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
  ip.sin_family = AF_INET;
  ip.sin_addr.s_addr = inet_addr("127.0.0.1");
  ip.sin_port = htons(atoi("9999"));
  memset(&pkt, 0, sizeof(pkt));
  pkt.tipo = 0;
  pkt.conn.id = 0;
  sendto(sock,(char*)&pkt, sizeof(pkt), 0, (SOCKADDR*)&ip, sizeof(ip));
  while(!id_cliente){
    recvfrom(sock, (char*)&pkt, sizeof(pkt), 0, NULL, NULL);
    id_cliente = pkt.conn.id;
  }
  printf("\nMi id_cliente es %d", id_cliente);

  while (1) {
    memset(&pkt, 0, sizeof(pkt));
    pkt.tipo = 1;
    pkt.data.cliente = id_cliente;
    printf("\nString: ");
    fgets(pkt.data.buffer, sizeof(pkt.data.buffer), stdin);

    sendto(sock, (char*)&pkt, sizeof(pkt), 0, (SOCKADDR*)&ip, sizeof(ip));
  }

  return 0;
}