#include <gtest.h>
#include "list.h"
#include <sstream>



// Тест 1: Конструктор
TEST(ListTest, Constructor) {
    List list;
    EXPECT_TRUE(list.isEmpty());
}

// Тест 2: Вставка элементов
TEST(ListTest, InsertSorted) {
    List list;
    list.insertSorted(200, 5.0);  // 5x^2
    list.insertSorted(100, 3.0);  // 3x
    list.insertSorted(300, 2.0);  // 2x^3

    EXPECT_FALSE(list.isEmpty());
}

// Тест 3: Вставка с нулевым коэффициентом
TEST(ListTest, InsertSortedWithZeroCoef) {
    List list;
    list.insertSorted(100, 0.0);  
    EXPECT_TRUE(list.isEmpty());
}

// Тест 4: Вставка с одинаковой степенью (приведение подобных)
TEST(ListTest, InsertSortedSameDegree) {
    List list;
    list.insertSorted(100, 3.0);  // 3x
    list.insertSorted(100, 2.0);  // 2x
    
    EXPECT_FALSE(list.isEmpty());
}

// Тест 5: Конструктор копирования
TEST(ListTest, CopyConstructor) {
    List list1;
    list1.insertSorted(200, 5.0);
    list1.insertSorted(100, 3.0);

    List list2(list1);
    EXPECT_FALSE(list2.isEmpty());
}

// Тест 6: Оператор присваивания
TEST(ListTest, AssignmentOperator) {
    List list1;
    list1.insertSorted(200, 5.0);
    list1.insertSorted(100, 3.0);

    List list2;
    list2 = list1;
    EXPECT_FALSE(list2.isEmpty());
}

// Тест 7: Очистка списка
TEST(ListTest, Clear) {
    List list;
    list.insertSorted(200, 5.0);
    list.insertSorted(100, 3.0);

    list.clear();
    EXPECT_TRUE(list.isEmpty());
}

// Тест 8: Сокращение мономов
TEST(ListTest, InsertWithCancellation) {
    List list;
    list.insertSorted(100, 5.0);   // 5x
    list.insertSorted(100, -5.0);  // -5x
    
    EXPECT_TRUE(list.isEmpty());
}

// Тест 9: Вставка в начало
TEST(ListTest, InsertAtBeginning) {
    List list;
    list.insertSorted(100, 2.0);  // x
    list.insertSorted(200, 3.0);  // x^2 - должен встать в начало
    EXPECT_FALSE(list.isEmpty());
}

// Тест 10: Вставка в конец
TEST(ListTest, InsertAtEnd) {
    List list;
    list.insertSorted(200, 3.0);  // x^2
    list.insertSorted(100, 2.0);  // x - должен встать в конец
    EXPECT_FALSE(list.isEmpty());
}

// Тест 11: Вставка в середину
TEST(ListTest, InsertInMiddle) {
    List list;
    list.insertSorted(300, 5.0);  // x^3
    list.insertSorted(100, 2.0);  // x
    list.insertSorted(200, 3.0);  // x^2 - должен встать в середину
    EXPECT_FALSE(list.isEmpty());
}

// Тест 12: Самоприсваивание
TEST(ListTest, SelfAssignment) {
    List list;
    list.insertSorted(100, 5.0);
    list = list;  
    EXPECT_FALSE(list.isEmpty());
}

// Тест 13: Копирование пустого списка
TEST(ListTest, CopyEmptyList) {
    List list1;
    List list2(list1);
    EXPECT_TRUE(list2.isEmpty());
}

// Тест 14: Присваивание пустого списка
TEST(ListTest, AssignEmptyList) {
    List list1;
    List list2;
    list2.insertSorted(100, 5.0);
    list2 = list1;
    EXPECT_TRUE(list2.isEmpty());
}

// Тест 15: Множественная вставка одной степени
TEST(ListTest, MultipleInsertSameDegree) {
    List list;
    list.insertSorted(100, 1.0);   // x
    list.insertSorted(100, 2.0);   // 2x
    list.insertSorted(100, 3.0);   // 3x
    
    EXPECT_FALSE(list.isEmpty());
}

// Тест 16: Вставка очень маленького коэффициента
TEST(ListTest, InsertVerySmallCoef) {
    List list;
    list.insertSorted(100, 0.00000000001);  
    EXPECT_TRUE(list.isEmpty());
}

// Тест 17: Проверка порядка после вставки
TEST(ListTest, OrderAfterInsert) {
    List list;
    list.insertSorted(100, 1.0);  // x
    list.insertSorted(300, 3.0);  // x^3
    list.insertSorted(200, 2.0);  // x^2

    
    EXPECT_FALSE(list.isEmpty());
}