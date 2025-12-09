/*
   Premium Cruise Control + ACC Simulation Server
*/

#define _CRT_SECURE_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

#include "../include/cruise.h"

#pragma comment(lib, "Ws2_32.lib")

#define PORT "8000"
#define BACKLOG 5
#define BUFSIZE 8192


static double now_seconds()
{
    return (double)clock() / (double)CLOCKS_PER_SEC;
}

int set_nonblocking(SOCKET s)
{
    u_long mode = 1;
    return ioctlsocket(s, FIONBIO, &mode);
}

double parse_value_param(const char* qs)
{
    if (!qs) return 0;
    const char* p = strstr(qs, "value=");
    if (!p) return 0;
    return atof(p + 6);
}


// ========================= handle_request ==========================
void handle_request(const char* req, char* resbuf, size_t resbufsz)
{
    const char* get = strstr(req, "GET ");
    if (!get) {
        snprintf(resbuf, resbufsz, "HTTP/1.1 400 Bad Request\r\n\r\n");
        return;
    }
    get += 4;

    const char* sp = strstr(get, " HTTP/");
    if (!sp) {
        snprintf(resbuf, resbufsz, "HTTP/1.1 400 Bad Request\r\n\r\n");
        return;
    }

    char path[512];
    size_t len = sp - get;
    if (len >= sizeof(path)) len = sizeof(path) - 1;
    strncpy(path, get, len);
    path[len] = '\0';

    char route[256], query[256];
    char* qm = strchr(path, '?');

    if (qm) {
        size_t rlen = qm - path;
        strncpy(route, path, rlen);
        route[rlen] = '\0';
        strncpy(query, qm + 1, sizeof(query) - 1);
        query[sizeof(query) - 1] = '\0';
    } else {
        strcpy(route, path);
        query[0] = '\0';
    }


    // -------------------------- /status ------------------------
    if (strcmp(route, "/status") == 0) {

        char body[512];
        snprintf(body, sizeof(body),
            "{"
            "\"current_speed\": %.2f,"
            "\"target_speed\": %.2f,"
            "\"throttle\": %.3f,"
            "\"rpm\": %.1f,"
            "\"gear\": %d,"
            "\"cruise_on\": %d,"
            "\"acc_on\": %d"
            "}",
            current_speed, target_speed,
            throttle, rpm, gear,
            cruise_on, acc_on
        );

        snprintf(resbuf, resbufsz,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: application/json\r\n"
            "Access-Control-Allow-Origin: *\r\n"
            "Content-Length: %zu\r\n\r\n"
            "%s",
            strlen(body), body
        );
        return;
    }


    // -------------------------- CONTROL ROUTES ------------------------
    if (strcmp(route, "/set_speed") == 0) {
        set_speed(parse_value_param(query));
        snprintf(resbuf, resbufsz, "HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin:* \r\n\r\nOK");
        return;
    }

    if (strcmp(route, "/increase") == 0) {
        increase_speed();
        snprintf(resbuf, resbufsz, "HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin:* \r\n\r\nOK");
        return;
    }

    if (strcmp(route, "/decrease") == 0) {
        decrease_speed();
        snprintf(resbuf, resbufsz, "HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin:* \r\n\r\nOK");
        return;
    }

    if (strcmp(route, "/brake") == 0) {
        apply_brake();
        snprintf(resbuf, resbufsz, "HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin:* \r\n\r\nOK");
        return;
    }

    if (strcmp(route, "/toggle_acc") == 0) {
        toggle_acc();
        snprintf(resbuf, resbufsz, "HTTP/1.1 200 OK\r\nAccess-Control-Allow-Origin:* \r\n\r\nOK");
        return;
    }

    snprintf(resbuf, resbufsz,
        "HTTP/1.1 404 Not Found\r\nAccess-Control-Allow-Origin:* \r\n\r\nNot Found");
}



// ========================= main server loop ==========================
int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2,2), &wsa) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    struct addrinfo hints, *res;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(NULL, PORT, &hints, &res) != 0) {
        printf("getaddrinfo failed\n");
        WSACleanup();
        return 1;
    }

    SOCKET listen_sock = socket(res->ai_family, res->ai_socktype, res->ai_protocol);
    if (listen_sock == INVALID_SOCKET) {
        printf("socket failed\n");
        freeaddrinfo(res);
        WSACleanup();
        return 1;
    }

    char yes = 1;
    setsockopt(listen_sock, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof(yes));

    if (bind(listen_sock, res->ai_addr, (int)res->ai_addrlen) == SOCKET_ERROR) {
        printf("bind failed\n");
        closesocket(listen_sock);
        freeaddrinfo(res);
        WSACleanup();
        return 1;
    }

    freeaddrinfo(res);

    if (listen(listen_sock, BACKLOG) == SOCKET_ERROR) {
        printf("listen failed\n");
        closesocket(listen_sock);
        WSACleanup();
        return 1;
    }

    set_nonblocking(listen_sock);

    printf("Server running at http://localhost:%s\n", PORT);

    char buf[BUFSIZE];
    double last = now_seconds();

    while (1) {

        SOCKET client = accept(listen_sock, NULL, NULL);
        if (client != INVALID_SOCKET) {

            int r = recv(client, buf, BUFSIZE - 1, 0);
            if (r > 0) {
                buf[r] = '\0';

                char response[4096];
                handle_request(buf, response, sizeof(response));
                send(client, response, (int)strlen(response), 0);
            }
            closesocket(client);
        }

        // PHYSICS UPDATE every ~50ms
        double now = now_seconds();
        if (now - last >= 0.05) {
            update_physics();
            last = now;
        }

        Sleep(5);
    }

    closesocket(listen_sock);
    WSACleanup();
    return 0;
}
