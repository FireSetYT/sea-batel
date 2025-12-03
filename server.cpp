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

    SOCKET серверСокет = socket(AF_INET, SOCK_STREAM, 0);
    if (серверСокет == INVALID_SOCKET) { 
        cerr << "Помилка створення сокета\n"; 
        return 1; 
    }

    sockaddr_in адреса{};
    адреса.sin_family = AF_INET;
    адреса.sin_port = htons(5555);
    адреса.sin_addr.s_addr = INADDR_ANY;

    if (bind(серверСокет, (sockaddr*)&адреса, sizeof(адреса)) == SOCKET_ERROR) { 
        cerr << "Помилка прив'язки сокета\n"; 
        return 1; 
    }
    listen(серверСокет, 1);

    cout << "Очікування підключення друга...\n";
    SOCKET клієнтСокет = accept(серверСокет, nullptr, nullptr);
    if (клієнтСокет == INVALID_SOCKET) { 
        cerr << "Не вдалося прийняти підключення\n"; 
        return 1; 
    }
    cout << "Друг підключився!\n";

    int моїX, моїY;
    cout << "Розташуйте свій корабель (x y 0-4): ";
    cin >> моїX >> моїY;

    bool граЗавершена = false;
    char буфер[32];

    while (!граЗавершена) {
        // 1. Хід сервера
        int x, y;
        cout << "Ваш хід! Введіть координати для пострілу: ";
        cin >> x >> y;
        sprintf(буфер, "%d %d", x, y);
        if (send(клієнтСокет, буфер, strlen(буфер), 0) == SOCKET_ERROR) { 
            cerr << "Помилка відправки даних\n"; 
            break; 
        }

        int len = recv(клієнтСокет, буфер, sizeof(буфер) - 1, 0);
        if (len <= 0) { cerr << "Клієнт відключився\n"; break; }
        буфер[len] = 0;
        cout << "Відповідь друга: " << буфер;
        if (strstr(буфер, "HIT")) { cout << "Ви перемогли!\n"; break; }

        // 2. Хід клієнта
        len = recv(клієнтСокет, буфер, sizeof(буфер) - 1, 0);
        if (len <= 0) { cerr << "Клієнт відключився\n"; break; }
        буфер[len] = 0;

        int ex, ey;
        if (sscanf(буфер, "%d %d", &ex, &ey) != 2) { cerr << "Некоректні дані від клієнта\n"; break; }
        cout << "Друг вистрілив у: " << ex << " " << ey << "\n";

        if (ex == моїX && ey == моїY) {
            send(клієнтСокет, "HIT\n", 4, 0);
            cout << "Ваш корабель знищено. Ви програли.\n";
            break;
        } else {
            send(клієнтСокет, "MISS\n", 5, 0);
        }
    }

    closesocket(клієнтСокет);
    closesocket(серверСокет);
    WSACleanup();
}
