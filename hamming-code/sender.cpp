
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    string ip;

    cout << "Enter receiver IP: ";
    cin >> ip;

    server.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(clientSocket, (sockaddr*)&server,
                sizeof(server)) == SOCKET_ERROR) {

        cout << "Connection failed!";
        closesocket(clientSocket);
        WSACleanup();
        return 0;
    }

    cout << "Connected to receiver!\n";

    char ch;

    cout << "Enter a character: ";
    cin >> ch;

    // Convert character to 7-bit ASCII
    int code[12] = {0};

    int data[] = {3, 5, 6, 7, 9, 10, 11};

    int ascii = (int)ch;

    for (int i = 6; i >= 0; i--) {
        code[data[i]] = ascii % 2;
        ascii /= 2;
    }

    // Calculate even parity bits
    int parity[] = {1, 2, 4, 8};

    for (int p : parity) {

        int count = 0;

        for (int i = 1; i <= 11; i++) {
            if ((i & p) && i != p)
                count += code[i];
        }

        code[p] = count % 2;
    }

    string packet = "";

    for (int i = 1; i <= 11; i++)
        packet += code[i] + '0';

    cout << "\nASCII Data: ";

    for (int p : data)
        cout << code[p];

    cout << "\nGenerated Hamming Code: " << packet;

    // Simulate transmission error
    char choice;

    cout << "\n\nIntroduce error? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {

        packet[4] = (packet[4] == '0') ? '1' : '0';

        cout << "Error introduced at bit position 5!";
    }

    cout << "\nSending Packet: " << packet;

    packet += '\n';

    send(clientSocket, packet.c_str(), packet.length(), 0);

    cout << "\nPacket sent successfully!\n";

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
