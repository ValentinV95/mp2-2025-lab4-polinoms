#include <gtest.h>
#include "polinom.h"
#include <sstream>


// Тест 1: Конструктор по умолчанию
TEST(PolinomTest, DefaultConstructor) {
    Polinom p;
    EXPECT_TRUE(p.isEmpty());
}

// Тест 2: Добавление монома
TEST(PolinomTest, AddMonom) {
    Polinom p;
    p.addMonom(200, 3.0);  // 3x^2
    EXPECT_FALSE(p.isEmpty());
}

// Тест 3: Добавление через inputMonom
TEST(PolinomTest, InputMonom) {
    Polinom p;
    p.inputMonom(5.0, 2, 1, 0);  // 5x^2y
    EXPECT_FALSE(p.isEmpty());
}

// Тест 4: Проверка недопустимой степени
TEST(PolinomTest, InvalidDegree) {
    Polinom p;
    
    testing::internal::CaptureStdout();
    p.addMonom(1000, 3.0);  
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(p.isEmpty());  
    EXPECT_TRUE(output.find("Ошибка") != std::string::npos);
}

// Тест 5: Сложение простых полиномов
TEST(PolinomTest, Addition) {
    Polinom p1, p2;
    p1.inputMonom(2, 1, 0, 0);  // 2x
    p1.inputMonom(3, 0, 0, 0);  // 3

    p2.inputMonom(1, 1, 0, 0);  // x
    p2.inputMonom(-1, 0, 0, 0); // -1

    Polinom result = p1 + p2;

    
    Polinom expected;
    expected.inputMonom(3, 1, 0, 0);
    expected.inputMonom(2, 0, 0, 0);

    EXPECT_EQ(result, expected);
}

// Тест 6: Сложение с сокращением
TEST(PolinomTest, AdditionWithCancellation) {
    Polinom p1, p2;
    p1.inputMonom(2, 1, 0, 0);   // 2x
    p1.inputMonom(3, 0, 1, 0);   // 3y

    p2.inputMonom(-2, 1, 0, 0);  // -2x
    p2.inputMonom(5, 0, 1, 0);   // 5y

    Polinom result = p1 + p2;

    
    Polinom expected;
    expected.inputMonom(8, 0, 1, 0);

    EXPECT_EQ(result, expected);
}

// Тест 7: Вычитание
TEST(PolinomTest, Subtraction) {
    Polinom p1, p2;
    p1.inputMonom(5, 1, 0, 0);  // 5x
    p1.inputMonom(3, 0, 0, 0);  // 3

    p2.inputMonom(2, 1, 0, 0);  // 2x
    p2.inputMonom(1, 0, 0, 0);  // 1

    Polinom result = p1 - p2;

   
    Polinom expected;
    expected.inputMonom(3, 1, 0, 0);
    expected.inputMonom(2, 0, 0, 0);

    EXPECT_EQ(result, expected);
}

// Тест 8: Умножение на скаляр
TEST(PolinomTest, MultiplicationByScalar) {
    Polinom p;
    p.inputMonom(2, 1, 0, 0);  // 2x
    p.inputMonom(3, 0, 1, 0);  // 3y

    Polinom result = p * 2.0;

    
    Polinom expected;
    expected.inputMonom(4, 1, 0, 0);
    expected.inputMonom(6, 0, 1, 0);

    EXPECT_EQ(result, expected);
}

// Тест 9: Умножение на ноль
TEST(PolinomTest, MultiplicationByZero) {
    Polinom p;
    p.inputMonom(2, 1, 0, 0);  // 2x
    p.inputMonom(3, 0, 1, 0);  // 3y

    Polinom result = p * 0.0;

    EXPECT_TRUE(result.isEmpty());
}

// Тест 10: Умножение на отрицательное число
TEST(PolinomTest, MultiplicationByNegative) {
    Polinom p;
    p.inputMonom(2, 1, 0, 0);  // 2x
    p.inputMonom(3, 0, 0, 0);  // 3

    Polinom result = p * (-1.0);

    
    Polinom expected;
    expected.inputMonom(-2, 1, 0, 0);
    expected.inputMonom(-3, 0, 0, 0);

    EXPECT_EQ(result, expected);
}

// Тест 11: Умножение полиномов
TEST(PolinomTest, PolinomMultiplication) {
    Polinom p1, p2;
    p1.inputMonom(1, 1, 0, 0);  // x
    p1.inputMonom(1, 0, 0, 0);  // 1

    p2.inputMonom(1, 1, 0, 0);  // x
    p2.inputMonom(2, 0, 0, 0);  // 2

    Polinom result = p1 * p2;

    
    Polinom expected;
    expected.inputMonom(1, 2, 0, 0);  // x^2
    expected.inputMonom(3, 1, 0, 0);  // 3x
    expected.inputMonom(2, 0, 0, 0);  // 2

    EXPECT_EQ(result, expected);
}

// Тест 12: Разность квадратов
TEST(PolinomTest, DifferenceOfSquares) {
    Polinom p1, p2;
    p1.inputMonom(1, 1, 0, 0);   // x
    p1.inputMonom(1, 0, 0, 0);   // 1

    p2.inputMonom(1, 1, 0, 0);   // x
    p2.inputMonom(-1, 0, 0, 0);  // -1

    Polinom result = p1 * p2;

    
    Polinom expected;
    expected.inputMonom(1, 2, 0, 0);   // x^2
    expected.inputMonom(-1, 0, 0, 0);  // -1

    EXPECT_EQ(result, expected);
}

// Тест 13: Умножение с тремя переменными
TEST(PolinomTest, MultiplicationThreeVariables) {
    Polinom p1, p2;
    p1.inputMonom(1, 1, 1, 0);  // xy
    p2.inputMonom(1, 0, 0, 1);  // z

    Polinom result = p1 * p2;

   
    Polinom expected;
    expected.inputMonom(1, 1, 1, 1);  // xyz

    EXPECT_EQ(result, expected);
}

// Тест 14: Превышение степени при умножении
TEST(PolinomTest, MultiplicationExceedingDegree) {
    Polinom p1, p2;
    p1.inputMonom(1, 5, 0, 0);  // x^5
    p2.inputMonom(1, 5, 0, 0);  // x^5

    
    testing::internal::CaptureStdout();
    Polinom result = p1 * p2;
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(result.isEmpty());
    EXPECT_TRUE(output.find("Ошибка") != std::string::npos);
}

// Тест 15: Равенство полиномов
TEST(PolinomTest, EqualityOperator) {
    Polinom p1, p2;
    p1.inputMonom(2, 1, 0, 0);  // 2x
    p1.inputMonom(3, 0, 1, 0);  // 3y

    p2.inputMonom(2, 1, 0, 0);  // 2x
    p2.inputMonom(3, 0, 1, 0);  // 3y

    EXPECT_TRUE(p1 == p2);
}

// Тест 16: Равенство с разным порядком
TEST(PolinomTest, EqualityDifferentOrder) {
    Polinom p1, p2;
    p1.inputMonom(3, 0, 1, 0);  // 3y
    p1.inputMonom(2, 1, 0, 0);  // 2x

    p2.inputMonom(2, 1, 0, 0);  // 2x
    p2.inputMonom(3, 0, 1, 0);  // 3y

    EXPECT_TRUE(p1 == p2);  
}

// Тест 17: Неравенство
TEST(PolinomTest, InequalityOperator) {
    Polinom p1, p2;
    p1.inputMonom(2, 1, 0, 0);  // 2x
    p1.inputMonom(3, 0, 1, 0);  // 3y

    p2.inputMonom(2, 1, 0, 0);  // 2x
    p2.inputMonom(4, 0, 1, 0);  // 4y 

    EXPECT_TRUE(p1 != p2);
}

// Тест 18: Конструктор копирования
TEST(PolinomTest, CopyConstructor) {
    Polinom p1;
    p1.inputMonom(2, 2, 0, 0);  // 2x^2
    p1.inputMonom(3, 1, 0, 0);  // 3x
    p1.inputMonom(1, 0, 0, 0);  // 1

    Polinom p2(p1);
    EXPECT_EQ(p1, p2);
}

// Тест 19: Оператор присваивания
TEST(PolinomTest, AssignmentOperator) {
    Polinom p1;
    p1.inputMonom(2, 2, 0, 0);  // 2x^2
    p1.inputMonom(3, 1, 0, 0);  // 3x

    Polinom p2;
    p2 = p1;
    EXPECT_EQ(p1, p2);
}

// Тест 20: Сложное выражение
TEST(PolinomTest, ComplexExpression) {
    Polinom p1, p2;
    p1.inputMonom(1, 2, 0, 0);  // x^2
    p1.inputMonom(1, 0, 2, 0);  // y^2

    p2.inputMonom(1, 1, 0, 0);  // x
    p2.inputMonom(-1, 0, 1, 0); // -y

    Polinom result = (p1 + p2) * 2.0;

    Polinom expected;
    expected.inputMonom(2, 2, 0, 0);   // 2x^2
    expected.inputMonom(2, 0, 2, 0);   // 2y^2
    expected.inputMonom(2, 1, 0, 0);   // 2x
    expected.inputMonom(-2, 0, 1, 0);  // -2y

    EXPECT_EQ(result, expected);
}

// Тест 21: Полином с тремя переменными
TEST(PolinomTest, ThreeVariablePolinom) {
    Polinom p;
    p.inputMonom(3, 2, 1, 0);  // 3x^2y
    p.inputMonom(2, 1, 1, 2);  // 2xyz^2
    p.inputMonom(-5, 1, 1, 1); // -5xyz

    EXPECT_FALSE(p.isEmpty());
}

// Тест 22: Константный полином
TEST(PolinomTest, ConstantPolinom) {
    Polinom p;
    p.inputMonom(5, 0, 0, 0);  // 5

    EXPECT_FALSE(p.isEmpty());
}

// Тест 23: Нулевой полином после операции
TEST(PolinomTest, ZeroPolinomAfterOperation) {
    Polinom p1, p2;
    p1.inputMonom(1, 1, 0, 0);  // x
    p1.inputMonom(1, 0, 0, 0);  // 1

    p2.inputMonom(1, 1, 0, 0);  // x
    p2.inputMonom(1, 0, 0, 0);  // 1

    Polinom result = p1 - p2;

    EXPECT_TRUE(result.isEmpty());
}

// Тест 24: Очистка полинома
TEST(PolinomTest, ClearPolinom) {
    Polinom p;
    p.inputMonom(2, 1, 0, 0);  // 2x
    p.inputMonom(3, 0, 1, 0);  // 3y

    p.clear();
    EXPECT_TRUE(p.isEmpty());
}

// Тест 25: Самоприсваивание
TEST(PolinomTest, SelfAssignment) {
    Polinom p;
    p.inputMonom(5, 1, 0, 0);  // 5x

    p = p;  
    EXPECT_FALSE(p.isEmpty());
}

// Тест 26: Пустые полиномы
TEST(PolinomTest, EmptyPolinoms) {
    Polinom p1, p2;

    Polinom sum = p1 + p2;
    EXPECT_TRUE(sum.isEmpty());

    Polinom diff = p1 - p2;
    EXPECT_TRUE(diff.isEmpty());

    Polinom prod = p1 * p2;
    EXPECT_TRUE(prod.isEmpty());
}

// Тест 27: Отрицательные степени (проверка защиты)
TEST(PolinomTest, NegativeDegrees) {
    Polinom p;

    testing::internal::CaptureStdout();
    p.inputMonom(5, -1, 0, 0);  
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(p.isEmpty());
    EXPECT_TRUE(output.find("Ошибка") != std::string::npos);
}

// Тест 28: Большие коэффициенты
TEST(PolinomTest, LargeCoefficients) {
    Polinom p;
    p.inputMonom(1000000.5, 2, 1, 3);  

    EXPECT_FALSE(p.isEmpty());
}

// Тест 29: Дробные коэффициенты
TEST(PolinomTest, FractionalCoefficients) {
    Polinom p;
    p.inputMonom(3.14159, 1, 1, 1);  

    EXPECT_FALSE(p.isEmpty());
}

// Тест 30: Умножение с приведением подобных
TEST(PolinomTest, MultiplicationWithSimplification) {
    Polinom p1, p2;
    p1.inputMonom(1, 1, 0, 0);  // x
    p1.inputMonom(1, 0, 1, 0);  // y

    p2.inputMonom(1, 1, 0, 0);  // x
    p2.inputMonom(-1, 0, 1, 0); // -y

    Polinom result = p1 * p2;

   
    Polinom expected;
    expected.inputMonom(1, 2, 0, 0);   // x^2
    expected.inputMonom(-1, 0, 2, 0);  // -y^2

    EXPECT_EQ(result, expected);
}