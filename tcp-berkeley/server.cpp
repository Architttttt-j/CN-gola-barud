
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <vector>
#include <mutex>
#include <algorithm>

using namespace std;

vector<SOCKET> clients;
mutex mtx;

void broadcastMessage(string message, SOCKET sender)
{
    lock_guard<mutex> lock(mtx);

    for (SOCKET client : clients)
    {
        if (client != sender)
        {
            send(client, message.c_str(), message.length(), 0);
        }
    }
}

void handleClient(SOCKET client)
{
    char buffer[1024];

    while (true)
    {
        int bytes = recv(client, buffer, sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        string message(buffer, bytes);

        cout << "Client: " << message << endl;

        broadcastMessage(message, client);
    }

    {
        lock_guard<mutex> lock(mtx);

        clients.erase(
            remove(clients.begin(), clients.end(), client),
            clients.end()
        );
    }

    cout << "Client disconnected\n";

    closesocket(client);
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket;
    sockaddr_in server, client;
    int clientSize = sizeof(client);

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    listen(serverSocket, 5);

    cout << "Chat Server Started...\n";
    cout << "Waiting for clients...\n";

    while (true)
    {
        SOCKET clientSocket = accept(
            serverSocket,
            (sockaddr*)&client,
            &clientSize
        );

        if (clientSocket == INVALID_SOCKET)
            continue;

        {
            lock_guard<mutex> lock(mtx);
            clients.push_back(clientSocket);
        }

        cout << "New client connected!\n";

        thread(handleClient, clientSocket).detach();
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
