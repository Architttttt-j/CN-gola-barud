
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
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));
    listen(s, 1);

    cout << "Waiting for sender..." << endl;

    SOCKET client = accept(s, NULL, NULL);

    char frame[20], ack[20];

    while(true) {

        int bytes = recv(client, frame, sizeof(frame), 0);

        if(bytes <= 0)
            break;

        cout << "\nReceived: " << frame << endl;

        sprintf(ack, "ACK Received");

        send(client, ack, sizeof(ack), 0);

        cout << "ACK Sent" << endl;
    }

    closesocket(client);
    closesocket(s);
    WSACleanup();

    return 0;
}
