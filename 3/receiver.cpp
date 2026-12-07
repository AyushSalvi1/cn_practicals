
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSock, (sockaddr*)&serverAddr, sizeof(serverAddr));

    listen(serverSock, 1);

    cout << "Waiting for sender...\n";

    SOCKET clientSock = accept(serverSock, NULL, NULL);

    char buffer[13] = {0};
    int received = 0;

    while (received < 12)
    {
        int n = recv(clientSock, buffer + received, 12 - received, 0);

        if (n <= 0)
        {
            cout << "Receive failed!\n";
            closesocket(clientSock);
            closesocket(serverSock);
            WSACleanup();
            return 1;
        }

        received += n;
    }

    string code(buffer, 12);

    cout << "\nReceived Hamming Code: " << code << endl;

    int h[13] = {0};

    for (int i = 1; i <= 12; i++)
        h[i] = code[i - 1] - '0';

    int syndrome = 0;

    for (int p : {1, 2, 4, 8})
    {
        int x = 0;

        for (int i = 1; i <= 12; i++)
        {
            if (i & p)
                x ^= h[i];
        }

        if (x)
            syndrome += p;
    }

    if (syndrome == 0)
    {
        cout << "No error detected!\n";
    }
    else
    {
        cout << "Error detected at position: " << syndrome << endl;

        h[syndrome] ^= 1;

        cout << "Error corrected successfully!\n";
    }

    cout << "Corrected Hamming Code: ";

    for (int i = 1; i <= 12; i++)
        cout << h[i];

    int pos[] = {3, 5, 6, 7, 9, 10, 11, 12};
    int ascii = 0;

    for (int i = 0; i < 8; i++)
        ascii = (ascii << 1) | h[pos[i]];

    cout << "\nOriginal ASCII Character: " << char(ascii);
    cout << "\nASCII Decimal Value: " << ascii << endl;

    closesocket(clientSock);
    closesocket(serverSock);
    WSACleanup();

    return 0;
}
