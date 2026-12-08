
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdint>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <direct.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

const int PORT = 8080;
const int BUFFER_SIZE = 1200;

uint32_t readNumber(const char* p) {
    uint32_t n;
    memcpy(&n, p, 4);
    return ntohl(n);
}

void sendAck(SOCKET s, sockaddr_in client, int len, uint32_t seq) {
    char ack[5];
    ack[0] = 'A';

    uint32_t n = htonl(seq);
    memcpy(ack + 1, &n, 4);

    sendto(s, ack, 5, 0, (sockaddr*)&client, len);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (serverSocket == INVALID_SOCKET) {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddr,
             sizeof(serverAddr)) == SOCKET_ERROR) {
        cout << "Bind failed!" << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    _mkdir("received_files");

    cout << "UDP Server waiting for files..." << endl;

    while (true) {
        char buffer[BUFFER_SIZE];
        sockaddr_in clientAddr{};
        int clientLen = sizeof(clientAddr);

        int n = recvfrom(serverSocket, buffer, sizeof(buffer), 0,
                         (sockaddr*)&clientAddr, &clientLen);

        if (n < 11 || buffer[0] != 'M')
            continue;

        uint16_t nameLength;
        memcpy(&nameLength, buffer + 1, 2);
        nameLength = ntohs(nameLength);

        uint64_t fileSize = 0;

        for (int i = 0; i < 8; i++) {
            fileSize = (fileSize << 8) |
                       (unsigned char)buffer[3 + i];
        }

        if (nameLength == 0 || nameLength > 255 ||
            n != 11 + nameLength) {
            continue;
        }

        string filename(buffer + 11, nameLength);

        size_t pos = filename.find_last_of("/\\");
        if (pos != string::npos)
            filename = filename.substr(pos + 1);

        if (filename.empty() || filename == "." || filename == "..")
            continue;

        string outputPath = "received_files/" + filename;

        ofstream file(outputPath, ios::binary);

        if (!file) {
            cout << "Cannot create file!" << endl;
            continue;
        }

        // Acknowledge file metadata.
        sendAck(serverSocket, clientAddr, clientLen, 0xFFFFFFFF);

        uint64_t received = 0;
        uint32_t expectedSeq = 0;

        while (received < fileSize) {
            clientLen = sizeof(clientAddr);

            n = recvfrom(serverSocket, buffer, sizeof(buffer), 0,
                         (sockaddr*)&clientAddr, &clientLen);

            // Handle retransmitted metadata.
            if (n >= 11 && buffer[0] == 'M') {
                sendAck(serverSocket, clientAddr, clientLen,
                        0xFFFFFFFF);
                continue;
            }

            if (n < 5 || buffer[0] != 'D')
                continue;

            uint32_t seq = readNumber(buffer + 1);
            int dataLength = n - 5;

            if (seq == expectedSeq) {
                if (dataLength <= 0 ||
                    received + dataLength > fileSize) {
                    continue;
                }

                file.write(buffer + 5, dataLength);

                received += dataLength;
                expectedSeq++;

                sendAck(serverSocket, clientAddr, clientLen, seq);

                cout << "\rReceived: " << received
                     << " / " << fileSize << " bytes" << flush;
            }
            else if (expectedSeq > 0 && seq == expectedSeq - 1) {
                // Duplicate packet: send ACK again.
                sendAck(serverSocket, clientAddr, clientLen, seq);
            }
        }

        file.close();

        cout << "\nFile received successfully: "
             << outputPath << endl;
    }

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
