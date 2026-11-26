#include "stdio.h"
#include "winsock.h"
#include "struct.h"
#pragma comment(lib,"ws2_32.lib")

int main()
{
    WSADATA wsa;
    SOCKET sock;
    struct sockaddr_in ip;
    struct Clientes cli;

    WSAStartup(MAKEWORD(2,0),&wsa);
    sock=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    ip.sin_family=AF_INET; //IPva
    ip.sin_addr.s_addr = inet_addr("127.0.0.1");
    ip.sin_port = htons(7979);
    connect(sock, (SOCKADDR*)&ip, sizeof(ip));
    while(1){
        memset(&cli,0,sizeof(cli));
        printf("\nIntroduzca ID: ");
        scanf("%d",&cli.id);
        getchar();
        printf("\nIntroduzca Nombre: ");
        fgets(cli.nombre, sizeof(cli.nombre), stdin);
        cli.nombre[strlen(cli.nombre) - 1] = '\0';
        printf("\nIntroduzca CMD: ");
        fgets(cli.cmd, sizeof(cli.cmd), stdin);
        send(sock,(char*)&cli,sizeof(cli),0);
    }

    return 0;
}