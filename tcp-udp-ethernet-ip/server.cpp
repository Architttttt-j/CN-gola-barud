
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // TCP Communication
    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(5000);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));
    listen(serverSocket, 1);

    cout << "Waiting for TCP connection..." << endl;

    SOCKET clientSocket = accept(serverSocket, NULL, NULL);

    char buffer[1024] = {0};

    recv(clientSocket, buffer, sizeof(buffer), 0);

    cout << "TCP Client: " << buffer << endl;

    const char* reply = "Hello from TCP Server";
    send(clientSocket, reply, strlen(reply), 0);

    closesocket(clientSocket);
    closesocket(serverSocket);

    // UDP Communication
    cout << "\nWaiting for UDP packet..." << endl;

    SOCKET udpSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in udpServer;
    udpServer.sin_family = AF_INET;
    udpServer.sin_port = htons(6000);
    udpServer.sin_addr.s_addr = INADDR_ANY;

    bind(udpSocket, (sockaddr*)&udpServer, sizeof(udpServer));

    sockaddr_in client;
    int clientLen = sizeof(client);

    char udpBuffer[1024] = {0};

    recvfrom(udpSocket, udpBuffer, sizeof(udpBuffer), 0,
             (sockaddr*)&client, &clientLen);

    cout << "UDP Client: " << udpBuffer << endl;

    const char* udpReply = "Hello from UDP Server";

    sendto(udpSocket, udpReply, strlen(udpReply), 0,
           (sockaddr*)&client, clientLen);

    closesocket(udpSocket);

    WSACleanup();

    return 0;
}
