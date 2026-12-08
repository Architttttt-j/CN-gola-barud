
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>

using namespace std;

SOCKET clientSocket;

void receiveMessages()
{
    char buffer[1024];

    while (true)
    {
        int bytes = recv(clientSocket, buffer, sizeof(buffer), 0);

        if (bytes <= 0)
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

    sockaddr_in server;

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    // Replace with server computer's IP address
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR)
    {
        cout << "Connection failed!\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to Chat Server!\n";
    cout << "Type /exit to leave the chat.\n";

    thread receiver(receiveMessages);

    string message;

    while (true)
    {
        cout << "Enter message: ";
        getline(cin, message);

        if (message == "/exit")
            break;

        message += "\n";

        send(clientSocket, message.c_str(), message.length(), 0);
    }

    shutdown(clientSocket, SD_BOTH);
    closesocket(clientSocket);

    receiver.join();

    WSACleanup();

    return 0;
}
