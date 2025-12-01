#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#pragma comment(lib, "ws2_32.lib")

#define NUM_CONN 300

int main(void)
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET socks[NUM_CONN];
    struct sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(9000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    for (int i = 0; i < NUM_CONN; i++) {
        socks[i] = socket(AF_INET, SOCK_STREAM, 0);
        if (connect(socks[i], (struct sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
            printf("connect %d 실패\n", i);
            break;
        }
        printf("conn %d OK\n", i);
    }

    printf("연결 유지 중... 아무 키나 누르면 종료\n");
    getchar();

    for (int i = 0; i < NUM_CONN; i++) {
        if (socks[i] != INVALID_SOCKET)
            closesocket(socks[i]);
    }

    WSACleanup();
    return 0;
}
