
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int choice;

    cout << "DNS LOOKUP PROGRAM\n";
    cout << "1. URL to IP Address\n";
    cout << "2. IP Address to URL\n";
    cout << "Enter your choice: ";
    cin >> choice;

    if (choice == 1)
    {
        char url[100];

        cout << "Enter URL: ";
        cin >> url;

        hostent *host = gethostbyname(url);

        if (host == NULL)
        {
            cout << "DNS lookup failed\n";
        }
        else
        {
            in_addr **address = (in_addr **)host->h_addr_list;

            cout << "IP Address: "
                 << inet_ntoa(*address[0]) << endl;
        }
    }
    else if (choice == 2)
    {
        char ip[50];

        cout << "Enter IP Address: ";
        cin >> ip;

        in_addr addr;
        inet_pton(AF_INET, ip, &addr);

        hostent *host = gethostbyaddr(
            (char *)&addr,
            sizeof(addr),
            AF_INET
        );

        if (host == NULL)
        {
            cout << "Hostname not found\n";
        }
        else
        {
            cout << "Hostname: " << host->h_name << endl;
        }
    }
    else
    {
        cout << "Invalid choice\n";
    }

    WSACleanup();

    return 0;
}
