#include <iostream>
#include <windows.h>
#include "polinom.h"
using namespace std;


Polinom inputPolinom() {
    Polinom p;
    int n;

    cout << "Сколько мономов будет в полиноме? ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "\nМоном номер " << (i + 1) << ":" << endl;

        double coef;
        int x, y, z;

        cout << "  Введите коэффициент: ";
        cin >> coef;

        cout << "  Введите степень x (0-9): ";
        cin >> x;

        cout << "  Введите степень y (0-9): ";
        cin >> y;

        cout << "  Введите степень z (0-9): ";
        cin >> z;

        p.inputMonom(coef, x, y, z);
    }

    return p;
}

// Главное меню
void printMenu() {
    cout << "\n========================================" << endl;
    cout << "  КАЛЬКУЛЯТОР ПОЛИНОМОВ (3 ПЕРЕМЕННЫЕ)" << endl;
    cout << "========================================" << endl;
    cout << "1. Ввести первый полином" << endl;
    cout << "2. Ввести второй полином" << endl;
    cout << "3. Сложить полиномы (P1 + P2)" << endl;
    cout << "4. Вычесть полиномы (P1 - P2)" << endl;
    cout << "5. Умножить полином на число" << endl;
    cout << "6. Умножить полиномы (P1 * P2)" << endl;
    cout << "7. Показать полиномы" << endl;
    cout << "8. Примеры работы" << endl;
    cout << "0. Выход" << endl;
    cout << "========================================" << endl;
    cout << "Ваш выбор: ";
}

// Примеры
void showExamples() {
    cout << "\n=== ПРИМЕРЫ РАБОТЫ ПРОГРАММЫ ===" << endl;

    
    cout << "\nПример 1: Сложение" << endl;
    Polinom p1, p2;
    p1.inputMonom(2, 2, 0, 0);  // 2x^2
    p1.inputMonom(3, 0, 1, 0);  // 3y

    p2.inputMonom(1, 2, 0, 0);  // x^2
    p2.inputMonom(-1, 0, 1, 0); // -y
    p2.inputMonom(5, 0, 0, 0);  // 5

    cout << "P1 = " << p1 << endl;
    cout << "P2 = " << p2 << endl;
    Polinom sum = p1 + p2;
    cout << "P1 + P2 = " << sum << endl;

    
    cout << "\nПример 2: Умножение на константу" << endl;
    Polinom p3;
    p3.inputMonom(1, 1, 0, 0);  // x
    p3.inputMonom(1, 0, 1, 0);  // y
    p3.inputMonom(1, 0, 0, 1);  // z

    cout << "P = " << p3 << endl;
    Polinom scaled = p3 * 3.0;
    cout << "P * 3 = " << scaled << endl;

    
    cout << "\nПример 3: Умножение полиномов" << endl;
    Polinom p4, p5;
    p4.inputMonom(1, 1, 0, 0);  // x
    p4.inputMonom(1, 0, 0, 0);  // 1

    p5.inputMonom(1, 1, 0, 0);  // x
    p5.inputMonom(-1, 0, 0, 0); // -1

    cout << "P1 = " << p4 << endl;
    cout << "P2 = " << p5 << endl;
    Polinom product = p4 * p5;
    cout << "P1 * P2 = " << product << endl;

    cout << "\n================================" << endl;
}


int main() {
    
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Polinom p1, p2;
    int choice;

    cout << "Добро пожаловать в калькулятор полиномов!" << endl;
    cout << "\nКак вводить полиномы:" << endl;
    cout << "- Программа попросит указать количество мономов" << endl;
    cout << "- Для каждого монома нужно ввести:" << endl;
    cout << "  * Коэффициент (например: 3 или -2.5)" << endl;
    cout << "  * Степени x, y, z (числа от 0 до 9)" << endl;
    cout << "\nПример: моном 3x^2y вводится как:" << endl;
    cout << "  Коэффициент: 3" << endl;
    cout << "  Степень x: 2" << endl;
    cout << "  Степень y: 1" << endl;
    cout << "  Степень z: 0" << endl;

    
    while (true) {
        printMenu();
        cin >> choice;

        
        if (choice == 1) {
            cout << "\n--- Ввод первого полинома ---" << endl;
            p1 = inputPolinom();
            cout << "\nP1 = " << p1 << endl;
        }
        else if (choice == 2) {
            cout << "\n--- Ввод второго полинома ---" << endl;
            p2 = inputPolinom();
            cout << "\nP2 = " << p2 << endl;
        }
        else if (choice == 3) {
            Polinom result = p1 + p2;
            cout << "\nРезультат: P1 + P2 = " << result << endl;
        }
        else if (choice == 4) {
            Polinom result = p1 - p2;
            cout << "\nРезультат: P1 - P2 = " << result << endl;
        }
        else if (choice == 5) {
            double k;
            int num;

            cout << "\nВведите число для умножения: ";
            cin >> k;

            cout << "Какой полином умножить? (1 или 2): ";
            cin >> num;

            if (num == 1) {
                Polinom result = p1 * k;
                cout << "\nРезультат: " << k << " * P1 = " << result << endl;
            }
            else if (num == 2) {
                Polinom result = p2 * k;
                cout << "\nРезультат: " << k << " * P2 = " << result << endl;
            }
            else {
                cout << "\nОшибка! Нужно ввести 1 или 2." << endl;
            }
        }
        else if (choice == 6) {
            Polinom result = p1 * p2;
            cout << "\nРезультат: P1 * P2 = " << result << endl;
        }
        else if (choice == 7) {
            cout << "\n--- Текущие полиномы ---" << endl;
            cout << "P1 = " << p1 << endl;
            cout << "P2 = " << p2 << endl;
        }
        else if (choice == 8) {
            showExamples();
        }
        else if (choice == 0) {
            cout << "\nГудбааай!" << endl;
            break;
        }
        else {
            cout << "\nОшибка! Неверный выбор." << endl;
        }
    }

    return 0;
}