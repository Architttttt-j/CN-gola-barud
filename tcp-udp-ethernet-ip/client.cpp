
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    const char* IP = "192.168.31.100";

    // TCP Communication
    SOCKET tcpSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    inet_pton(AF_INET, IP, &server.sin_addr);

    connect(tcpSocket, (sockaddr*)&server, sizeof(server));

    const char* message = "Hello from TCP Client";

    send(tcpSocket, message, strlen(message), 0);

    char buffer[1024] = {0};

    recv(tcpSocket, buffer, sizeof(buffer), 0);

    cout << "TCP Server: " << buffer << endl;

    closesocket(tcpSocket);

    // UDP Communication
    SOCKET udpSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in udpServer;
    udpServer.sin_family = AF_INET;
    udpServer.sin_port = htons(6000);
    inet_pton(AF_INET, IP, &udpServer.sin_addr);

    const char* udpMessage = "Hello from UDP Client";

    sendto(udpSocket, udpMessage, strlen(udpMessage), 0,
           (sockaddr*)&udpServer, sizeof(udpServer));

    char udpBuffer[1024] = {0};

    sockaddr_in from;
    int fromLen = sizeof(from);

    recvfrom(udpSocket, udpBuffer, sizeof(udpBuffer), 0,
             (sockaddr*)&from, &fromLen);

    cout << "UDP Server: " << udpBuffer << endl;

    closesocket(udpSocket);

    WSACleanup();

    return 0;
}
