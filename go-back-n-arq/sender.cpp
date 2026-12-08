
#include <iostream>
#include <winsock2.h>
using namespace std;

void sendInt(SOCKET s, int num) {
    num = htonl(num);
    send(s, (char*)&num, sizeof(num), 0);
}

int recvInt(SOCKET s) {
    int num;
    recv(s, (char*)&num, sizeof(num), MSG_WAITALL);
    return ntohl(num);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&server, sizeof(server));

    int n, windowSize;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> windowSize;

    int base = 0;

    while(base < n) {

        cout << "\nSending window:\n";

        int count = min(windowSize, n - base);

        // Send all frames in the window
        for(int i = base; i < base + count; i++) {
            cout << "Sending Frame " << i << endl;
            sendInt(s, i);
        }

        // Receive ACKs
        int ack;

        for(int i = 0; i < count; i++) {
            ack = recvInt(s);
            cout << "Received ACK: " << ack << endl;
        }

        // Update base using cumulative ACK
        if(ack > base) {
            base = ack;
        }

        if(base < n) {
            cout << "Retransmitting from Frame " << base << endl;
        }
    }

    // End communication
    sendInt(s, -1);

    cout << "\nAll frames sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
