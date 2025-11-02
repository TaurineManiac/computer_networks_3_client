#include <iostream>
#include "inputCheck.h"
#pragma comment(lib, "ws2_32.lib")
#include <winsock2.h>
#pragma warning(disable:4996)
#include <chrono>
#include <thread>
#include <windows.h>

using namespace mylib;
using namespace std;



int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    cout << "13.	Осуществить взаимодействие клиента и сервера на основе протокола TCP/IP. "
            "Реализовать параллельное соединение с использованием многопоточности."
            " Функциональные возможности клиента реализовать следующим образом: клиент вводит с клавиатуры "
            "строку символов и посылает ее серверу. Признак окончания ввода строки – нажатие  клавиши 'Ввод'. "
            "Функциональные возможности сервера реализовать следующим образом: сервер, получив эту строку, должен"
            " в полученной строке символов поменять местами символы на четных и нечетных позициях. "
            "Полученную строку возвратить назад клиенту. " << endl;

    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData)==WSAVERNOTSUPPORTED) {
        cout << "не вышло подключиться" << endl;
    }
    SOCKADDR_IN addr;
    addr.sin_addr.s_addr = inet_addr("10.82.246.23");
    addr.sin_family = AF_INET;
    addr.sin_port = htons(1234);
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        WSACleanup();
        cout << "не удалось создать сокет " << endl;
    }
    int counter = 0;
    while (true) {
        if (connect(sock, (SOCKADDR *)&addr, sizeof(addr)) == SOCKET_ERROR) {
            counter++;
            cout << "не удалось подключиться, спим 5 секунд" << endl;
            this_thread::sleep_for(chrono::seconds(5));
            if (counter==50) {
                WSACleanup();
                return 0;
            }
        }
        else {
           break;
        }
    }


    char buffer[1024];
    memset(buffer, '\0', sizeof(buffer));

    recv(sock, buffer, sizeof(buffer), 0);
    cout << buffer << endl;

    string str = checkTryToInputString(false);

    send(sock, str.c_str(), str.size(), 0);

    char buffer2[1024];
    memset(buffer2, '\0', sizeof(buffer2));
    recv(sock, buffer2, sizeof(buffer2), 0);
    cout << buffer2 << endl;


    closesocket(sock);
    WSACleanup();

    return 0;

}
