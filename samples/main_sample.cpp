#include "tpolinom.h"
#include <iostream>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    cout << "Lab 4. Polinoms." << endl;

    try {
        TPolinom p1, p2, res;

        cout << "Vvedite P1 (count, then pairs coeff-ind):" << endl;
        cout << "Example: 1 2.0 200 (means 2x^2)" << endl;
        cin >> p1;

        cout << "Vvedite P2:" << endl;
        cin >> p2;

        cout << "P1 = " << p1 << endl;
        cout << "P2 = " << p2 << endl;

        cout << "Sum: " << (p1 + p2) << endl;
        cout << "Mult: " << (p1 * p2) << endl;

    }
    catch (const char* error) {
        cout << "Error: " << error << endl;
    }

    return 0;
}