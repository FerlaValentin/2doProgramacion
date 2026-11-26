#include <stdio.h>
#include <winsock.h>
#include "struct_udp.h"

#pragma comment(lib, "Ws2_32.lib")

int main() {
  WSADATA wsa;
  SOCKET sock;

  struct packet pkt;
  struct sockaddr_in ip, iptmp;
  char buffer[1024];
  int ip_size = sizeof(iptmp);
  int clientes = 0;

  WSAStartup(MAKEWORD(2, 0), &wsa);
  sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
  ip.sin_family = AF_INET;
  ip.sin_addr.s_addr = inet_addr("0.0.0.0");
  ip.sin_port = htons(9999);
  bind(sock, (SOCKADDR*)&ip, sizeof(ip)); // like connect 🙂

  while (1) {
    memset(&pkt, 0, sizeof(pkt));

    recvfrom(sock, (char*)&pkt, sizeof(pkt), 0, (SOCKADDR*)&iptmp, &ip_size);

    if(pkt.tipo == 0){
      clientes++;
      pkt.conn.id = clientes;
      sendto(sock, (char*)&pkt, sizeof(pkt), 0, (SOCKADDR*)&iptmp, ip_size);
    }
    else if(pkt.tipo == 1){
      printf("\nDatos cliente:%d-->%s", pkt.data.cliente, pkt.data.buffer);
    }

    printf("\nIP:%s:%d recived %s", inet_ntoa(iptmp.sin_addr), ntohs(iptmp.sin_port), buffer);
  }

  return 0;
}