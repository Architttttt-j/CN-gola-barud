
#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

bool sendAll(SOCKET s, char* data, int size) {
    int total = 0;

    while(total < size) {
        int n = send(s, data + total, size - total, 0);
        if(n <= 0) return false;
        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(client, (sockaddr*)&addr, sizeof(addr)) < 0) {
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    int choice;

    while(true) {

        cout << "\n===== TCP SOCKET MENU =====" << endl;
        cout << "1. Say Hello to Each Other" << endl;
        cout << "2. File Transfer" << endl;
        cout << "3. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        int netChoice = htonl(choice);

        if(!sendAll(client, (char*)&netChoice, sizeof(netChoice)))
            break;

        if(choice == 1) {

            char msg[100] = "Hello from Client";

            sendAll(client, msg, sizeof(msg));

            char reply[100] = {0};

            int bytes = recv(client, reply, sizeof(reply), 0);

            if(bytes <= 0) break;

            cout << "Server says: " << reply << endl;
        }

        else if(choice == 2) {

            char filename[100];

            cout << "Enter file name: ";
            cin >> filename;

            ifstream file(filename, ios::binary | ios::ate);

            if(!file) {
                cout << "File not found!" << endl;
                continue;
            }

            int size = (int)file.tellg();
            file.seekg(0, ios::beg);

            int netSize = htonl(size);

            sendAll(client, (char*)&netSize, sizeof(netSize));

            char buffer[1024];

            while(file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {

                if(!sendAll(client, buffer, (int)file.gcount())) {
                    cout << "Transfer failed!" << endl;
                    break;
                }
            }

            file.close();

            cout << "File sent successfully!" << endl;
        }

        else if(choice == 3) {

            cout << "Exiting..." << endl;
            break;
        }

        else {
            cout << "Invalid choice!" << endl;
        }
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
