#include <stdio.h>
#include <stdint.h>

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "user32.lib")

#define PORT 4242

enum opcode {
    CMD_NONE = 0x00,
    CMD_LEFT = 0x01,
    CMD_RIGHT = 0x02
};

int32_t main(int32_t argc, char **argv) {
    if (argc < 2) {
        printf("Usage: .\\client <address>\n");
        return 1;
    }

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed: %d\n", WSAGetLastError());
        return 1;
    }

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    struct sockaddr_in dest = {0};
    dest.sin_family = AF_INET;
    dest.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &dest.sin_addr) != 1) {
        printf("Invalid IP address: %s\n", argv[1]);
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    uint8_t last_cmd = CMD_NONE;
    while (1) {
        if (GetAsyncKeyState('Q') & 0x8000) {
            uint8_t cmd = CMD_NONE;
            sendto(sock, (const char*) &cmd, 1, 0, (struct sockaddr *) &dest, sizeof(dest));
            break;
        }

        uint8_t cmd = CMD_NONE;
        if (GetAsyncKeyState(VK_LEFT) & 0x8000) {
            cmd = CMD_LEFT;
        } else if (GetAsyncKeyState(VK_RIGHT) & 0x8000) {
            cmd = CMD_RIGHT;
        }

        if (cmd != CMD_NONE || last_cmd != CMD_NONE) {
            sendto(sock, (const char*) &cmd, 1, 0, (struct sockaddr *) &dest, sizeof(dest));
            last_cmd = cmd;
        }

        Sleep(20); // 50Hz
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}