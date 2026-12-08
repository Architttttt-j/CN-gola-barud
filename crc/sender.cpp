
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string divide(string data, string key) {

    int n = key.length();

    for (int i = 0; i <= (int)data.length() - n; i++) {

        if (data[i] == '1') {
            for (int j = 0; j < n; j++) {
                data[i + j] =
                    (data[i + j] == key[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(data.length() - n + 1);
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket;
    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);

    string ip;

    cout << "Enter receiver IP address: ";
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
    string data = "";

    for (int i = 6; i >= 0; i--)
        data += ((ch >> i) & 1) + '0';

    cout << "\nASCII Data: " << data;

    // Generate CRC
    string appended = data + "000";

    string crc = divide(appended, "1011");

    string packet = data + crc;

    cout << "\nCRC Bits: " << crc;
    cout << "\nGenerated Packet: " << packet;

    // Simulate transmission error
    char choice;

    cout << "\n\nIntroduce error? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y') {
        packet[2] = (packet[2] == '0') ? '1' : '0';
        cout << "Error introduced!";
    }

    cout << "\nSending Packet: " << packet;

    packet += '\n';

    send(clientSocket, packet.c_str(), packet.length(), 0);

    cout << "\nPacket sent successfully!\n";

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}
