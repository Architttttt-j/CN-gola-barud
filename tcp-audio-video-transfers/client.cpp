// client.cpp

#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

bool sendAll(SOCKET s, const char* data, int size) {
    int total = 0;

    while (total < size) {
        int n = send(s, data + total, size - total, 0);
        if (n <= 0) return false;
        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    if (connect(clientSocket, (sockaddr*)&serverAddr,
                sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Connection failed! Start the server first." << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

    int choice;
    cout << "\n1. Audio File Transfer";
    cout << "\n2. Video File Transfer";
    cout << "\nEnter your choice: ";
    cin >> choice;
    cin.ignore();

    if (choice != 1 && choice != 2) {
        cout << "Invalid choice!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    string path;
    cout << "Enter complete file path: ";
    getline(cin, path);

    ifstream file(path, ios::binary | ios::ate);

    if (!file) {
        cout << "File not found!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    uint64_t fileSize = (uint64_t)file.tellg();
    file.seekg(0, ios::beg);

    // Extract only the filename from the path.
    size_t pos = path.find_last_of("/\\");
    string filename = (pos == string::npos)
                      ? path : path.substr(pos + 1);

    if (filename.empty() || filename.size() >= 256) {
        cout << "Invalid filename or filename too long!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Send filename in a fixed 256-byte field.
    char nameBuffer[256] = {};
    copy(filename.begin(), filename.end(), nameBuffer);

    if (!sendAll(clientSocket, nameBuffer, 256)) {
        cout << "Failed to send filename!" << endl;
        return 1;
    }

    // Convert file size to 8-byte big-endian format.
    char sizeBuffer[8];

    for (int i = 7; i >= 0; i--) {
        sizeBuffer[i] = (char)(fileSize & 0xFF);
        fileSize >>= 8;
    }

    if (!sendAll(clientSocket, sizeBuffer, 8)) {
        cout << "Failed to send file size!" << endl;
        return 1;
    }

    char buffer[4096];
    bool success = true;

    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        if (!sendAll(clientSocket, buffer, (int)file.gcount())) {
            success = false;
            break;
        }
    }

    file.close();

    if (success)
        cout << "File sent successfully!" << endl;
    else
        cout << "File transfer failed!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}