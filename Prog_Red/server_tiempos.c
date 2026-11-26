#include <windows.h>
#include "stdio.h"

int main()
{
    WSADATA wsa;
    SOCKET sock, sock_c;
    struct sockaddr_in ip;
    WSAStartup(MAKEWORD(2,0),&wsa);
    sock=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    ip.sin_family = AF_INET;
    ip.sin_addr.s_addr = inet_addr("0.0.0.0"); //CUALQUIER IP DEL SERVIDOR
    ip.sin_port=htons(9999); //PUERTO > 1024 PARA EVITAR PROBLEMAS DEL PERMISO
    bind(sock,(SOCKADDR*)&ip,sizeof(ip)); //32BITS. OBLIGATORIA EN SERVIDOR
    listen(sock, SOMAXCONN); //SOMACONN (INT)--> DEPENDE DEL SO. OBLIGATORIA EN SERVIDOR
    sock_c=accept(sock,NULL,NULL); //TCP OPCIONAL. UDP OBLIGATORIO
    printf("\nNuevo cliente...");
    send(sock_c,"ACK",3,0);
    while(1);

    return 0;
}