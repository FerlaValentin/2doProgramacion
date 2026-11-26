#include "stdio.h"
#include "windows.h"
#pragma comment(lib,"ws2_32.lib") //SI NO, HACER CL AGREGANDO "ws2_32.lib" AL FINAL DEL COMANDO 

int main(){
	LARGE_INTEGER freq, antes, despues;
	WSADATA wsa;
	SOCKET sock;
	struct sockaddr_in ip;
	char buffer[10];

	QueryPerformanceFrequency(&freq);
	WSAStartup(MAKEWORD(2,0),&wsa);
	sock=socket(AF_INET,SOCK_STREAM,IPPROTO_TCP);
	ip.sin_family=AF_INET;
	ip.sin_addr.s_addr=inet_addr("127.0.0.1"); //IP DEL SERVER. EN ESTE CASO LOCALHOST
	ip.sin_port=htons(9999);
	QueryPerformanceCounter(&antes);
	printf("\nContador: %lld", antes.QuadPart);
	////////////////////////////////////////////
	connect(sock,(SOCKADDR*)&ip,sizeof(ip));
	recv(sock,buffer,sizeof(buffer),0);
	/////////////////////////////////////////////
	QueryPerformanceCounter(&despues);
	printf("\nContador: %lld", despues.QuadPart);
	printf("\nHan pasado: %lld", (despues.QuadPart - antes.QuadPart));
	printf("\nHan pasado: %lld segundos\nRecibido: %s", (despues.QuadPart - antes.QuadPart) / freq.QuadPart, buffer);

	return 0;
}