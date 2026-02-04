#include "tpolinom.h"
#include <gtest.h>

// проверка создания
TEST(TPolinom, can_create_polinom) {
	ASSERT_NO_THROW(TPolinom p);
}

// вставки одного монома
TEST(TPolinom, can_add_monom) {
	TPolinom p;
	TMonom m = { 5.0, 123 };
	p.AddMonom(m);

	EXPECT_EQ(1, p.GetLength());
	EXPECT_DOUBLE_EQ(5.0, p.GetHead()->pNext->val.coeff);
}

// мономы сортируются по убыванию индекса
TEST(TPolinom, keeps_order_test) {
	TPolinom p;
	p.AddMonom({ 1.0, 100 });
	p.AddMonom({ 1.0, 200 });

	EXPECT_EQ(200, p.GetHead()->pNext->val.ind);
	EXPECT_EQ(100, p.GetHead()->pNext->pNext->val.ind);
}

// сложение и приведение подобных
TEST(TPolinom, addition_test) {
	TPolinom p1, p2;
	p1.AddMonom({ 2.0, 500 });
	p1.AddMonom({ 3.0, 100 });

	p2.AddMonom({ -2.0, 500 });
	p2.AddMonom({ 1.0, 50 });

	TPolinom res = p1 + p2;

	EXPECT_EQ(2, res.GetLength());
	EXPECT_DOUBLE_EQ(3.0, res.GetHead()->pNext->val.coeff);
}

// вычитание
TEST(TPolinom, subtraction_test) {
	TPolinom p1, p2;
	p1.AddMonom({ 10.0, 100 });
	p2.AddMonom({ 4.0, 100 });

	TPolinom res = p1 - p2;

	EXPECT_EQ(1, res.GetLength());
	EXPECT_DOUBLE_EQ(6.0, res.GetHead()->pNext->val.coeff);
}

// умножение
TEST(TPolinom, multiplication_test) {
	TPolinom p1, p2;
	p1.AddMonom({ 2.0, 100 });
	p2.AddMonom({ 3.0, 10 });

	TPolinom res = p1 * p2;

	EXPECT_EQ(110, res.GetHead()->pNext->val.ind);
	EXPECT_DOUBLE_EQ(6.0, res.GetHead()->pNext->val.coeff);
}

// степень выходит за 9
TEST(TPolinom, degree_overflow_test) {
	TPolinom p1, p2;
	p1.AddMonom({ 1.0, 900 });
	p2.AddMonom({ 1.0, 100 });

	ASSERT_ANY_THROW(p1 * p2);
}