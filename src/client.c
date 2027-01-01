#include <stdio.h>
#include <stdint.h>

#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "user32.lib")

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
    #include <winsock2.h>
    #include <ws2tcpip.h>

    #pragma comment(lib, "ws2_32.lib")

    #define INVALID_SOCK INVALID_SOCKET
    #define CLOSE_SOCK(s) closesocket(s)

    typedef SOCKET sock_t;
#else
    #include <poll.h>
    #include <unistd.h>
    #include <sys/socket.h>
    #include <arpa/inet.h>
    #include <netinet/in.h>
    
    #define INVALID_SOCK (-1)
    #define CLOSE_SOCK(s) close(s)

    typedef int sock_t;
#endif

#define PORT 4242

enum opcode {
    CMD_NONE  = 0x00,
    CMD_LEFT  = 0x01,
    CMD_RIGHT = 0x02
};

static void console_print(const char *message) {
    if (message == NULL) {
        return;
    }
    printf("\r\033[2K%s\nclient >> ", message);
    fflush(stdout);
}

static void print_help(void) {
    printf("\n\r\033[2KCommands:\n"
        " left: toggles left rotation\n"
        " right: toggles right rotation\n"
        " stop: sets motor to idle\n"
        " help: lists available commands\n"
        " exit: halts the program\n\nclient >> ");
    fflush(stdout);
}

int32_t main(int32_t argc, char **argv) {
    if (argc < 2) {
        printf("Usage: .\\client <address>\n");
        return 1;
    }

#ifdef _WIN32
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        printf("WSAStartup failed: %d\n", WSAGetLastError());
        return 1;
    }
#endif

    sock_t sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        printf("Socket creation failed: %d\n", WSAGetLastError());
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    struct sockaddr_in dest;
    memset(&dest, 0, sizeof(dest));
    dest.sin_family = AF_INET;
    dest.sin_port = htons(PORT);
    if (inet_pton(AF_INET, argv[1], &dest.sin_addr) != 1) {
        printf("Invalid IP address: %s\n", argv[1]);
        CLOSE_SOCK(sock);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    console_print("INFO: Client ready. Type 'help' for commands.");

    char input[256];
    uint8_t is_running = 1U;
    while (is_running) {
        uint8_t has_input = 0U;

#ifdef _WIN32
        if (_kbhit()) {
            has_input = 1U;
        }
#else
        struct pollfd pfd = {STDIN_FILENO, POLLIN, 0};
        if (poll(&pfd, 1, 100) > 0 && (pfd.revents & POLLIN)) {
            has_input = 1U;
        }
#endif

        if (has_input) {
            if (fgets(input, sizeof(input), stdin) != NULL) {
                size_t input_len = strlen(input);
                while (input_len > 0 && (input[input_len - 1] == '\n' || input[input_len - 1] == '\r')) {
                    input[input_len - 1] = '\0';
                    input_len--;
                }

                if (input_len > 0) {
                    if (strcmp(input, "left") == 0) {
                        uint8_t cmd = CMD_LEFT;
                        sendto(sock, (const char*) &cmd, 1, 0, (struct sockaddr*) &dest, sizeof(dest));
                        console_print("INFO: Sent LEFT.");
                    } else if (strcmp(input, "right") == 0) {
                        uint8_t cmd = CMD_RIGHT;
                        sendto(sock, (const char*) &cmd, 1, 0, (struct sockaddr*) &dest, sizeof(dest));
                        console_print("INFO: Sent RIGHT.");
                    } else if (strcmp(input, "stop") == 0) {
                        uint8_t cmd = CMD_NONE;
                        sendto(sock, (const char*) &cmd, 1, 0, (struct sockaddr*) &dest, sizeof(dest));
                        console_print("INFO: Sent STOP.");
                    } else if (strcmp(input, "help") == 0) {
                        print_help();
                    } else if (strcmp(input, "exit") == 0) {
                        uint8_t cmd = CMD_NONE;
                        sendto(sock, (const char*) &cmd, 1, 0, (struct sockaddr*) &dest, sizeof(dest));
                        printf("\r\033[2KHalting..\n");
                        fflush(stdout);
                        is_running = 0U;
                    } else {
                        console_print("INFO: Unknown command.");
                    }
                } else {
                    printf("client >> ");
                    fflush(stdout);
                }
            }
        }

#ifdef _WIN32
        Sleep(20); // 50Hz
#endif
    }

    CLOSE_SOCK(sock);
#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}