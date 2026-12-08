
#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdint>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

const int PORT = 8080;
const int CHUNK_SIZE = 1024;

const uint32_t META_ACK = 0xFFFFFFFF;

bool waitForAck(SOCKET s, uint32_t expected) {
    char ack[10];

    sockaddr_in from{};
    int fromLen = sizeof(from);

    int n = recvfrom(s, ack, sizeof(ack), 0,
                     (sockaddr*)&from, &fromLen);

    if (n == 5 && ack[0] == 'A') {
        uint32_t received;

        memcpy(&received, ack + 1, 4);
        received = ntohl(received);

        return received == expected;
    }

    return false;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Socket creation failed!" << endl;
        WSACleanup();
        return 1;
    }

    // Set ACK timeout to one second.
    int timeout = 1000;

    setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);

    // Change this IP for another computer.
    inet_pton(AF_INET, "127.0.0.1", &serverAddr.sin_addr);

    int choice;

    cout << "\n===== UDP FILE TRANSFER =====";
    cout << "\n1. Script File";
    cout << "\n2. Text File";
    cout << "\n3. Audio File";
    cout << "\n4. Video File";
    cout << "\nEnter your choice: ";

    cin >> choice;
    cin.ignore();

    if (choice < 1 || choice > 4) {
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

    size_t pos = path.find_last_of("/\\");

    string filename = (pos == string::npos)
                      ? path : path.substr(pos + 1);

    if (filename.empty() || filename.size() > 255) {
        cout << "Invalid filename!" << endl;
        return 1;
    }

    // Prepare metadata packet.
    // Format: M + filename length + file size + filename.

    char metadata[300];

    metadata[0] = 'M';

    uint16_t nameLength = htons((uint16_t)filename.size());

    memcpy(metadata + 1, &nameLength, 2);

    uint64_t tempSize = fileSize;

    for (int i = 10; i >= 3; i--) {
        metadata[i] = (char)(tempSize & 0xFF);
        tempSize >>= 8;
    }

    memcpy(metadata + 11, filename.c_str(), filename.size());

    int metadataSize = 11 + (int)filename.size();

    // Send metadata with retransmission.
    bool acknowledged = false;

    for (int attempt = 1; attempt <= 10; attempt++) {
        sendto(clientSocket, metadata, metadataSize, 0,
               (sockaddr*)&serverAddr, sizeof(serverAddr));

        if (waitForAck(clientSocket, META_ACK)) {
            acknowledged = true;
            break;
        }

        cout << "Metadata ACK timeout. Retry "
             << attempt << endl;
    }

    if (!acknowledged) {
        cout << "Server did not acknowledge metadata!" << endl;
        file.close();
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    char buffer[CHUNK_SIZE];
    uint32_t seq = 0;
    bool success = true;

    // Send file in chunks.
    while (file.read(buffer, CHUNK_SIZE) || file.gcount() > 0) {
        int dataLength = (int)file.gcount();

        char packet[CHUNK_SIZE + 5];

        packet[0] = 'D';

        uint32_t networkSeq = htonl(seq);

        memcpy(packet + 1, &networkSeq, 4);
        memcpy(packet + 5, buffer, dataLength);

        bool ackReceived = false;

        for (int attempt = 1; attempt <= 10; attempt++) {
            sendto(clientSocket, packet, dataLength + 5, 0,
                   (sockaddr*)&serverAddr, sizeof(serverAddr));

            if (waitForAck(clientSocket, seq)) {
                ackReceived = true;
                break;
            }

            cout << "Packet " << seq
                 << " timeout. Retry " << attempt << endl;
        }

        if (!ackReceived) {
            success = false;
            break;
        }

        seq++;
    }

    file.close();

    if (success)
        cout << "\nFile transferred successfully!" << endl;
    else
        cout << "\nFile transfer failed!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
