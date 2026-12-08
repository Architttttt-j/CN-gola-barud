// server.cpp

#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <winsock2.h>
#include <direct.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool receiveAll(SOCKET s, char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = recv(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 5);

    cout << "Server waiting for connections..." << endl;

    _mkdir("received_files");

    while (true) {
        SOCKET clientSocket = accept(serverSocket, NULL, NULL);

        if (clientSocket == INVALID_SOCKET) {
            cout << "Connection failed!" << endl;
            continue;
        }

        cout << "\nClient connected!" << endl;

        char filename[256] = {};
        char sizeBuffer[8];

        if (!receiveAll(clientSocket, filename, 256) ||
            !receiveAll(clientSocket, sizeBuffer, 8)) {
            cout << "Failed to receive file information." << endl;
            closesocket(clientSocket);
            continue;
        }

        // Convert the received 8-byte size into a number.
        uint64_t fileSize = 0;
        for (int i = 0; i < 8; i++) {
            fileSize = (fileSize << 8) |
                       (unsigned char)sizeBuffer[i];
        }

        // Keep only the filename, not any directory path.
        string name = filename;
        size_t pos = name.find_last_of("/\\");
        if (pos != string::npos)
            name = name.substr(pos + 1);

        if (name.empty() || name == "." || name == "..") {
            cout << "Invalid filename!" << endl;
            closesocket(clientSocket);
            continue;
        }

        string outputPath = "received_files/" + name;
        ofstream file(outputPath, ios::binary);

        if (!file) {
            cout << "Could not create output file." << endl;
            closesocket(clientSocket);
            continue;
        }

        char buffer[4096];
        uint64_t received = 0;
        bool success = true;

        while (received < fileSize) {
            int amount = (fileSize - received > sizeof(buffer))
                         ? sizeof(buffer)
                         : (int)(fileSize - received);

            int n = recv(clientSocket, buffer, amount, 0);

            if (n <= 0) {
                success = false;
                break;
            }

            file.write(buffer, n);
            received += n;
        }

        file.close();

        if (success && received == fileSize)
            cout << "File received successfully: " << outputPath << endl;
        else
            cout << "File transfer failed!" << endl;

        closesocket(clientSocket);
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}