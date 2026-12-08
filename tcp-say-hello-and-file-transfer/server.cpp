
#include <iostream>
#include <fstream>
#include <winsock2.h>
#include <algorithm>
using namespace std;

bool receiveAll(SOCKET s, char* data, int size) {
    int total = 0;

    while(total < size) {
        int n = recv(s, data + total, size - total, 0);
        if(n <= 0) return false;
        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Server waiting for client..." << endl;

    SOCKET client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    int choice;

    while(true) {

        if(!receiveAll(client, (char*)&choice, sizeof(choice)))
            break;

        choice = ntohl(choice);

        if(choice == 1) {

            char msg[100] = {0};

            receiveAll(client, msg, sizeof(msg));

            cout << "Client says: " << msg << endl;

            char reply[100] = "Hello from Server";

            send(client, reply, sizeof(reply), 0);

            cout << "Reply sent!" << endl;
        }

        else if(choice == 2) {

            int size;

            if(!receiveAll(client, (char*)&size, sizeof(size)))
                break;

            size = ntohl(size);

            ofstream file("received_file.txt", ios::binary);

            char buffer[1024];
            int remaining = size;

            while(remaining > 0) {

                int bytes = min(remaining, 1024);

                if(!receiveAll(client, buffer, bytes))
                    break;

                file.write(buffer, bytes);
                remaining -= bytes;
            }

            file.close();

            if(remaining == 0)
                cout << "File received successfully!" << endl;
            else
                cout << "File transfer failed!" << endl;
        }

        else if(choice == 3) {

            cout << "Client disconnected!" << endl;
            break;
        }
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
