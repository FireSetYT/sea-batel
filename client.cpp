#include <iostream>
#include <winsock2.h>
#include <cstring>
#include <windows.h>
#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP (65001);
    
    WSADATA w;
    if (WSAStartup(MAKEWORD(2,2), &w) != 0) {
        cerr << "Не вдалося ініціалізувати WSA\n"; 
        return 1;
    }

    SOCKET сокет = socket(AF_INET, SOCK_STREAM, 0);
    if (сокет == INVALID_SOCKET) { 
        cerr << "Помилка створення сокета\n"; 
        return 1; 
    }

    string ip;
    cout << "Введіть IP сервера: "; 
    cin >> ip;

    sockaddr_in адреса{};
    адреса.sin_family = AF_INET;
    адреса.sin_port = htons(5555);
    адреса.sin_addr.s_addr = inet_addr(ip.c_str());

    if (connect(сокет, (sockaddr*)&адреса, sizeof(адреса)) < 0) { 
        perror("connect"); 
        return 1; 
    }
    cout << "Підключено до сервера!\n";

    int моїX, моїY;
    cout << "Розташуйте свій корабель (x y 0-4): ";
    cin >> моїX >> моїY;

    bool граЗавершена = false;
    char буфер[32];

    while (!граЗавершена) {
        // 1. Отримуємо хід сервера
        int len = recv(сокет, буфер, sizeof(буфер)-1, 0);
        if (len <= 0) { cerr << "Сервер відключився\n"; break; }
        буфер[len] = 0;

        int ex, ey;
        if (sscanf(буфер, "%d %d", &ex, &ey) != 2) { cerr << "Некоректні дані від сервера\n"; break; }
        cout << "Сервер вистрілив у: " << ex << " " << ey << "\n";

        if (ex == моїX && ey == моїY) {
            send(сокет, "HIT\n", 4, 0);
            cout << "Ваш корабель знищено. Ви програли.\n";
            break;
        } else {
            send(сокет, "MISS\n", 5, 0);
        }

        // 2. Хід клієнта
        int x, y;
        cout << "Ваш хід! Введіть координати для пострілу: ";
        cin >> x >> y;
        sprintf(буфер, "%d %d", x, y);
        if (send(сокет, буфер, strlen(буфер), 0) == SOCKET_ERROR) { cerr << "Помилка відправки даних\n"; break; }

        len = recv(сокет, буфер, sizeof(буфер)-1, 0);
        if (len <= 0) { cerr << "Сервер відключився\n"; break; }
        буфер[len] = 0;
        cout << "Відповідь сервера: " << буфер;
        if (strstr(буфер, "HIT")) { cout << "Ви перемогли!\n"; break; }
    }

    closesocket(сокет);
    WSACleanup();
}
