
#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket;
    sockaddr_in server, client;
    int clientSize = sizeof(client);
    char buffer[1024] = {0};

    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8081);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    cout << "UDP Server waiting for message...\n";

    recvfrom(serverSocket, buffer, sizeof(buffer), 0,
             (sockaddr*)&client, &clientSize);

    cout << "Received: " << buffer << endl;

    sendto(serverSocket, "UDP Message Received", 21, 0,
           (sockaddr*)&client, clientSize);

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
