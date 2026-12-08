
#include <iostream>
#include <winsock2.h>
using namespace std;

bool sendAll(SOCKET s, char* data, int size) {
    int total = 0;

    while(total < size) {
        int n = send(s, data + total, size - total, 0);
        if(n <= 0) return false;
        total += n;
    }

    return true;
}

bool recvAll(SOCKET s, char* data, int size) {
    int total = 0;

    while(total < size) {
        int n = recv(s, data + total, size - total, 0);
        if(n <= 0) return false;
        total += n;
    }

    return true;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(client, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    int choice;

    while(true) {

        cout << "\n===== TCP CALCULATOR =====" << endl;
        cout << "1. Arithmetic Calculator" << endl;
        cout << "2. Trigonometry Calculator" << endl;
        cout << "3. Exit" << endl;

        cout << "Enter choice: ";
        cin >> choice;

        int netChoice = htonl(choice);

        if(!sendAll(client, (char*)&netChoice, sizeof(netChoice)))
            break;

        if(choice == 1) {

            double a, b;
            int op;

            cout << "\n1. Addition" << endl;
            cout << "2. Subtraction" << endl;
            cout << "3. Multiplication" << endl;
            cout << "4. Division" << endl;

            cout << "Enter operation: ";
            cin >> op;

            cout << "Enter two numbers: ";
            cin >> a >> b;

            sendAll(client, (char*)&a, sizeof(a));
            sendAll(client, (char*)&b, sizeof(b));

            int netOp = htonl(op);
            sendAll(client, (char*)&netOp, sizeof(netOp));

            double result;

            if(!recvAll(client, (char*)&result, sizeof(result)))
                break;

            cout << "Result: " << result << endl;
        }

        else if(choice == 2) {

            double angle;
            int op;

            cout << "\n1. Sine" << endl;
            cout << "2. Cosine" << endl;
            cout << "3. Tangent" << endl;

            cout << "Enter operation: ";
            cin >> op;

            cout << "Enter angle in degrees: ";
            cin >> angle;

            sendAll(client, (char*)&angle, sizeof(angle));

            int netOp = htonl(op);
            sendAll(client, (char*)&netOp, sizeof(netOp));

            double result;

            if(!recvAll(client, (char*)&result, sizeof(result)))
                break;

            cout << "Result: " << result << endl;
        }

        else if(choice == 3) {
            cout << "Exiting calculator..." << endl;
            break;
        }

        else {
            cout << "Invalid choice!" << endl;
        }
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
