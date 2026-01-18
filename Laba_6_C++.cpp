#include <iostream>
#include "Header.h"

using namespace std;

void main() {
    setlocale(LC_ALL, "RU");
    system("chcp 1251 > nul");

    int choise;
    do {
        cout << "Выберите задачу\n";
        cout << "1 - Клиенты фитнес центра\n";
        cout << "2 - Школьники\n";
        cout << "3 - Библиотека\n";
        cout << "0 - Выход\n";
        cout << "Выберите задачу: ";
        cin >> choise;
        cout << "\n";

        while (choise < 0 || choise > 3) {
            cout << "Тупой? Ещё раз: ";
            cin >> choise;
        }

        switch (choise) {
        case 1: zadacha1(); break;
        case 2: zadacha2(); break;
        case 3: zadacha3(); break;
        case 0: cout << "Пиздуй отсюда ишак\n"; break;
        }
    } while (choise != 0);
}