#include <iostream>
#include "polinom.h"

int main() {
	setlocale(LC_ALL, "Russian");
	std::cout << "Формат ввода : многочлен - одна строка вида ax ^ qy ^ wz ^ d +/- ... или axqywzd +/- ..., где a";
	std::cout << " - произвольное вещественное число, q, w, d - натуральные числа, меньше 10" << std::endl;
	std::cout << "степень и коэффициент 1 можно опустить, 1. счиается равным 1, если следующий символ - переменная" << std::endl;
	std::string pp, qq;
	getline(std::cin, pp);
	getline(std::cin, qq);
	polinom p, q;
	try {
		p = polinom(pp);
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "p: " << e.what();
		throw e;
	}
	try {
		q = polinom(qq);
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "q: " << e.what();
		throw e;
	}
	try {
		std::cout << (q * p);
	}
	catch (const std::invalid_argument& e) {
		std::cerr << "p*q: " << e.what();
		throw e;
	}
	return 0;
}