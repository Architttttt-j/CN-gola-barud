
#include <iostream>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;
    sockaddr_in server;
    int serverSize = sizeof(server);

    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8081);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    char message[] = "Hello from UDP Client";

    sendto(clientSocket, message, sizeof(message), 0,
           (sockaddr*)&server, sizeof(server));

    char buffer[1024] = {0};

    recvfrom(clientSocket, buffer, sizeof(buffer), 0,
             (sockaddr*)&server, &serverSize);

    cout << "Server Reply: " << buffer << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
