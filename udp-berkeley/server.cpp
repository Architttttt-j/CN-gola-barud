
#include <iostream>
#include <winsock2.h>
#include <thread>
#include <vector>
#include <mutex>

using namespace std;

vector<sockaddr_in> clients;
mutex mtx;

bool sameClient(sockaddr_in a, sockaddr_in b)
{
    return a.sin_addr.s_addr == b.sin_addr.s_addr &&
           a.sin_port == b.sin_port;
}

void broadcastMessage(char *message, int length,
                      sockaddr_in sender, SOCKET serverSocket)
{
    lock_guard<mutex> lock(mtx);

    for (auto client : clients)
    {
        if (!sameClient(client, sender))
        {
            sendto(serverSocket, message, length, 0,
                   (sockaddr*)&client, sizeof(client));
        }
    }
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket;
    sockaddr_in server, client;

    int clientSize = sizeof(client);
    char buffer[1024];

    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(8081);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));

    cout << "UDP Chat Server Started...\n";
    cout << "Waiting for messages...\n";

    while (true)
    {
        int bytes = recvfrom(serverSocket, buffer,
                             sizeof(buffer), 0,
                             (sockaddr*)&client, &clientSize);

        if (bytes == SOCKET_ERROR)
            continue;

        bool found = false;

        {
            lock_guard<mutex> lock(mtx);

            for (auto c : clients)
            {
                if (sameClient(c, client))
                {
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                clients.push_back(client);
                cout << "New client connected!\n";
            }
        }

        cout << "Client: ";
        cout.write(buffer, bytes);
        cout << endl;

        broadcastMessage(buffer, bytes, client, serverSocket);
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
