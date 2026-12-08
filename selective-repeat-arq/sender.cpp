
#include <iostream>
#include <winsock2.h>
#include <algorithm>

using namespace std;

void sendInt(SOCKET s, int num) {
    num = htonl(num);
    send(s, (char*)&num, sizeof(num), 0);
}

int recvInt(SOCKET s) {
    int num;
    int bytes = recv(s, (char*)&num, sizeof(num), MSG_WAITALL);

    if(bytes <= 0)
        return -1;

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

        int count = min(windowSize, n - base);

        bool ack[100] = {false};

        cout << "\nSending window:\n";

        // Send all frames
        for(int i = base; i < base + count; i++) {
            cout << "Sending Frame " << i << endl;
            sendInt(s, i);
        }
        
        // Receive ACKs with timeout
for(int i = 0; i < count; i++) {

    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(s, &readfds);

    timeval timeout;
    timeout.tv_sec = 2;
    timeout.tv_usec = 0;

    int result = select(0, &readfds, NULL, NULL, &timeout);

    if(result > 0) {

        int a = recvInt(s);

        if(a >= base && a < base + count) {
            ack[a - base] = true;
            cout << "Received ACK for Frame " << a << endl;
        }
    }
    else {
        cout << "ACK timeout!" << endl;
        break;
    }
}

        // Retransmit only missing frames
        for(int i = 0; i < count; i++) {

            if(!ack[i]) {
                cout << "Retransmitting Frame "
                     << base + i << endl;

                sendInt(s, base + i);

                int a = recvInt(s);

                cout << "Received ACK for Frame "
                     << a << endl;

                ack[i] = true;
            }
        }

        base += count;
    }

    sendInt(s, -1);

    cout << "\nAll frames sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}
