
#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);

    string ip;
    cout << "Enter Receiver IP Address: ";
    cin >> ip;

    inet_pton(AF_INET, ip.c_str(), &serverAddr.sin_addr);

    if (connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        cout << "Connection failed!";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    char ch;
    cout << "Enter ASCII character: ";
    cin >> ch;

    int h[13] = {0};

    int ascii = (unsigned char)ch;

    for (int i = 0; i < 8; i++)
        h[i + 1] = (ascii >> (7 - i)) & 1;

    int pos[] = {3, 5, 6, 7, 9, 10, 11, 12};

    for (int i = 0; i < 8; i++)
        h[pos[i]] = (ascii >> (7 - i)) & 1;

    int parity[] = {1, 2, 4, 8};

    for (int p : parity)
    {
        int x = 0;

        for (int i = 1; i <= 12; i++)
        {
            if ((i & p) && i != p)
                x ^= h[i];
        }

        h[p] = x;
    }

    cout << "\nGenerated Hamming Code: ";

    string code = "";

    for (int i = 1; i <= 12; i++)
    {
        code += char(h[i] + '0');
        cout << h[i];
    }

    int error;
    cout << "\nEnter error position (0 for no error, 1-12): ";
    cin >> error;

    if (error >= 1 && error <= 12)
        code[error - 1] = (code[error - 1] == '0') ? '1' : '0';

    cout << "\nTransmitted Code: " << code << endl;

    send(sock, code.c_str(), (int)code.length(), 0);

    cout << "Data sent successfully!\n";

    closesocket(sock);
    WSACleanup();

    return 0;
}
