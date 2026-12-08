
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket, clientSocket;

    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&server, sizeof(server));
    listen(serverSocket, 1);

    cout << "Waiting for sender...\n";

    clientSocket = accept(serverSocket, NULL, NULL);

    cout << "Sender connected!\n";

    char buffer[1024] = {0};
    string received = "";

    int bytes;

    while ((bytes = recv(clientSocket, buffer,
                         sizeof(buffer), 0)) > 0) {
        received.append(buffer, bytes);

        if (received.find('\n') != string::npos)
            break;
    }

    if (bytes <= 0) {
        cout << "Connection error!\n";
    }
    else {

        received.erase(received.find('\n'));

        cout << "\nReceived Code: " << received;

        int code[12] = {0};

        for (int i = 1; i <= 11; i++)
            code[i] = received[i - 1] - '0';

        int parity[] = {1, 2, 4, 8};
        int error = 0;

        // Calculate syndrome
        for (int p : parity) {

            int count = 0;

            for (int i = 1; i <= 11; i++) {
                if (i & p)
                    count += code[i];
            }

            if (count % 2 != 0)
                error += p;
        }

        cout << "\nError Position: " << error;

        // Correct error
        if (error != 0 && error <= 11) {
            code[error] = 1 - code[error];
            cout << "\nError Corrected!";
        }
        else {
            cout << "\nNo Error Detected!";
        }

        cout << "\nCorrected Code: ";

        for (int i = 1; i <= 11; i++)
            cout << code[i];

        // Extract original data bits
        int data[] = {3, 5, 6, 7, 9, 10, 11};
        int result = 0;

        for (int p : data)
            result = result * 2 + code[p];

        cout << "\nOriginal Character: " << (char)result;
        cout << endl;
    }

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
