
#include <iostream>
#include <winsock2.h>
#include <cmath>
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));
    listen(server, 1);

    cout << "Waiting for client..." << endl;

    SOCKET client = accept(server, NULL, NULL);

    int choice;
    double a, b, result;

    while(true) {

        recv(client, (char*)&choice, sizeof(choice), MSG_WAITALL);
        choice = ntohl(choice);

        if(choice == 3)
            break;

        if(choice == 1) {

            recv(client, (char*)&a, sizeof(a), MSG_WAITALL);
            recv(client, (char*)&b, sizeof(b), MSG_WAITALL);

            int op;
            recv(client, (char*)&op, sizeof(op), MSG_WAITALL);
            op = ntohl(op);

            if(op == 1)
                result = a + b;
            else if(op == 2)
                result = a - b;
            else if(op == 3)
                result = a * b;
            else if(op == 4 && b != 0)
                result = a / b;
            else
                result = 0;

            cout << "Arithmetic result: " << result << endl;
        }

        else if(choice == 2) {

            recv(client, (char*)&a, sizeof(a), MSG_WAITALL);

            int op;
            recv(client, (char*)&op, sizeof(op), MSG_WAITALL);
            op = ntohl(op);

            double rad = a * 3.14159265 / 180.0;

            if(op == 1)
                result = sin(rad);
            else if(op == 2)
                result = cos(rad);
            else
                result = tan(rad);

            cout << "Trigonometric result: " << result << endl;
        }

        send(client, (char*)&result, sizeof(result), 0);
    }

    cout << "Client disconnected." << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}
