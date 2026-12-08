
#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket, clientSocket;
    sockaddr_in server, client;
    int clientSize = sizeof(client);
    char buffer[1024];

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));
    listen(serverSocket, 5);

    cout << "TCP Server waiting for connection...\n";

    clientSocket = accept(serverSocket, (sockaddr*)&client, &clientSize);

    cout << "Client connected!\n";

    recv(clientSocket, buffer, sizeof(buffer), 0);
    cout << "Received: " << buffer << endl;

    send(clientSocket, "TCP Message Received", 21, 0);

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
