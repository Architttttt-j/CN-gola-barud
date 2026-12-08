
#include <iostream>
#include <winsock2.h>
using namespace std;

int recvInt(SOCKET s) {
    int num;
    int bytes = recv(s, (char*)&num, sizeof(num), MSG_WAITALL);

    if(bytes <= 0)
        return -1;

    return ntohl(num);
}

void sendInt(SOCKET s, int num) {
    num = htonl(num);
    send(s, (char*)&num, sizeof(num), 0);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Waiting for sender..." << endl;

    SOCKET client = accept(s, NULL, NULL);

    int expected = 0;
    int lostFrame;
    bool dropped = false;

    cout << "Enter frame number to simulate loss (-1 for none): ";
    cin >> lostFrame;

    while(true) {

        int frame = recvInt(client);

        if(frame == -1)
            break;

        cout << "\nReceived Frame: " << frame << endl;

        if(frame == lostFrame && !dropped) {

            cout << "Frame " << frame << " Lost!" << endl;
            dropped = true;

        }
        else if(frame == expected) {

            cout << "Frame " << frame << " Accepted" << endl;
            expected++;

        }
        else {

            cout << "Out of order! Frame rejected" << endl;

        }

        cout << "Sending ACK: " << expected << endl;
        sendInt(client, expected);
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
