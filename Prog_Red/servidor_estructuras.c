#include "stdio.h"
#include "winsock.h"
#include "struct.h"

int main(){
    WSADATA wsa;
    SOCKET sock, sock_c;
    struct sockaddr_in ip;
    struct Clientes cli;

    WSAStartup(MAKEWORD(2,0),&wsa);
    sock=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    ip.sin_family = AF_INET;
    ip.sin_addr.s_addr = inet_addr("0.0.0.0");
    ip.sin_port = htons(7979);
    bind(sock,(SOCKADDR*)&ip,sizeof(ip));
    listen(sock,SOMAXCONN);
    sock_c=accept(sock,NULL,NULL);
    printf("\nCliente Conectado...");
    while(1){
        memset(&cli, 0, sizeof(cli));
        recv(sock_c,(char*)&cli,sizeof(cli),0);
        printf("\nID:%d, Nombre:%s, CMD:%s", cli.id, cli.nombre, cli.cmd);
    }

    return 0;
}