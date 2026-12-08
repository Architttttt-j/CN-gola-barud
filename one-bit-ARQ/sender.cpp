
#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    int n;
    cout << "Enter number of frames: ";
    cin >> n;

    char frame[20], ack[20];

    int bit = 0;

    for(int i = 1; i <= n; i++) {

        sprintf(frame, "Frame %d Bit %d", i, bit);

        cout << "\nSending: " << frame << endl;
        send(s, frame, sizeof(frame), 0);

        recv(s, ack, sizeof(ack), 0);

        cout << "Received ACK: " << ack << endl;

        bit = 1 - bit;
    }

    closesocket(s);
    WSACleanup();

    return 0;
}
