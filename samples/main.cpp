#include "polynomial.h"

void displayMenu() {
    std::cout << "Polynomial Operations Menu:\n";
    std::cout << "1. Add Polynomials\n";
    std::cout << "2. Subtract Polynomials\n";
    std::cout << "3. Multiply Polynomial by a Scalar\n";
    std::cout << "4. Multiply Two Polynomials\n";
    std::cout << "5. Exit\n";
}

int main() {
    Polynomial p1, p2, result;
    int choice;
    double scalar;

    while (true) {
        displayMenu();
        std::cout << "Enter your choice: ";
        std::cin >> choice;

        switch (choice) {
        case 1:
            std::cout << "Enter first polynomial:\n";
            p1.inputPolynomial();
            p1.print();
            std::cout << "Enter second polynomial:\n";
            p2.inputPolynomial();
            p2.print();
            result = p1 + p2;
            result = result.combineLikeMonomials();
            result.print();
            break;

        case 2:
            std::cout << "Enter first polynomial:\n";
            p1.inputPolynomial();
            p1.print();
            std::cout << "Enter second polynomial:\n";
            p2.inputPolynomial();
            p2.print();
            result = p1 - p2;
            result = result.combineLikeMonomials();
            result.print();
            break;

        case 3:
            std::cout << "Enter first polynomial:\n";
            p1.inputPolynomial();
            p1.print();
            std::cout << "Enter scalar value: ";
            std::cin >> scalar;
            result = p1 * scalar;
            result = result.combineLikeMonomials();
            result.print();
            break;

        case 4:
            std::cout << "Enter first polynomial:\n";
            p1.inputPolynomial();
            p1.print();
            std::cout << "Enter second polynomial:\n";
            p2.inputPolynomial();
            p2.print();
            result = p1 * p2;
            result = result.combineLikeMonomials();
            result.print();
            break;

        case 5:
            std::cout << "Exiting...\n";
            return 0;

        default:
            std::cout << "Invalid choice. Please try again.\n";
        }
    }
}