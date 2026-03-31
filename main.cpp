#include <iostream>
#include "tasks.h"
#include "windows.h"

using namespace std;

int main() {
    int choice;
    SetConsoleOutputCP(65001);
    SetConsoleOutputCP(CP_UTF8);

    SetConsoleCP(65001);
    SetConsoleCP(CP_UTF8);

    do {
        cout << "\nВыберите задачу для решения:" << endl;
        cout << "1. Выбор артефактов" << endl;
        cout << "2. Хромой король" << endl;
        cout << "3. K-ичные числа" << endl;
        cout << "0. Выход" << endl;
        cout << "Ваш выбор: ";
        cin >> choice;

        switch (choice) {
            case 0:
                cout << "Выход из программы." << endl;
                break;
            case 1:
                Zad1();
                break;
            case 2:
                Zad2();
                break;
            case 3:
                Zad3();
                break;
            default:
                cout << "Неверный выбор!" << endl;
        }
    } while (choice != 0);

    return 0;
}