
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>

using namespace std;

SOCKET clientSocket;
sockaddr_in server;

void receiveMessages()
{
    char buffer[1024];

    while (true)
    {
        int serverSize = sizeof(server);

        int bytes = recvfrom(clientSocket, buffer,
                             sizeof(buffer), 0,
                             (sockaddr*)&server, &serverSize);

        if (bytes == SOCKET_ERROR)
            break;

        cout << "\nReceived: ";
        cout.write(buffer, bytes);
        cout << "\nEnter message: ";
        cout.flush();
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8081);

    // Replace with server computer's IP address
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "UDP Chat Client Started!\n";
    cout << "Type /exit to leave.\n";

    thread receiver(receiveMessages);

    string message;

    while (true)
    {
        cout << "Enter message: ";
        getline(cin, message);

        if (message == "/exit")
            break;

        message += "\n";

        sendto(clientSocket, message.c_str(),
               message.length(), 0,
               (sockaddr*)&server, sizeof(server));
    }

    closesocket(clientSocket);

    receiver.detach();

    WSACleanup();

    return 0;
}
