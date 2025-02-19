#include <gtest.h>
#include "monomial.h"

TEST(MonomialTest, DefaultConstructor) {
    Monomial m;
    EXPECT_DOUBLE_EQ(m.coefficient, 0.0);
    EXPECT_EQ(m.degree, 0);
}

TEST(MonomialTest, ParameterizedConstructorValid) {
    Monomial m(3.5, 2, 1, 0);
    EXPECT_DOUBLE_EQ(m.coefficient, 3.5);
    EXPECT_EQ(m.degree, 210);
}

TEST(MonomialTest, ParameterizedConstructorInvalidDegree) {
    EXPECT_THROW(Monomial m(1.0, 10, 0, 0), std::out_of_range);
    EXPECT_THROW(Monomial m(1.0, 0, 10, 0), std::out_of_range);
    EXPECT_THROW(Monomial m(1.0, 0, 0, 10), std::out_of_range);
}

TEST(MonomialTest, NegativeDegree) {
    EXPECT_THROW(Monomial m(1.0, -1, 0, 0), std::out_of_range);
}

TEST(ListTest, DefaultConstructor) {
    List l;
    EXPECT_EQ(l.next, nullptr);
}

TEST(ListTest, ParameterizedConstructor) {
    Monomial m(2.0, 1, 0, 0);
    List l(m);
    EXPECT_DOUBLE_EQ(l.monom.coefficient, 2.0);
    EXPECT_EQ(l.monom.degree, 100);
    EXPECT_EQ(l.next, nullptr);
}

TEST(ListTest, NextPointerInitialization) {
    Monomial m1(1.0, 1, 0, 0);
    Monomial m2(2.0, 0, 1, 0);
    List l1(m1);
    l1.next = new List(m2);
    EXPECT_DOUBLE_EQ(l1.next->monom.coefficient, 2.0);
    EXPECT_EQ(l1.next->monom.degree, 10);
}

TEST(ListTest, ChainedList) {
    Monomial m1(1.0, 1, 0, 0);
    Monomial m2(2.0, 0, 1, 0);
    Monomial m3(3.0, 0, 0, 1);

    List l1(m1);
    l1.next = new List(m2);
    l1.next->next = new List(m3);

    EXPECT_DOUBLE_EQ(l1.next->next->monom.coefficient, 3.0);
    EXPECT_EQ(l1.next->next->monom.degree, 1);
}

TEST(ListTest, EmptyList) {
    List l;
    EXPECT_EQ(l.next, nullptr);
}

TEST(MonomialTest, DegreeBoundary) {
    Monomial m1(1.0, 0, 0, 0);
    EXPECT_EQ(m1.degree, 0);
    Monomial m2(1.0, 9, 9, 9);
    EXPECT_EQ(m2.degree, 999);
}

TEST(MonomialTest, CoefficientZero) {
    Monomial m(0.0, 1, 1, 1);
    EXPECT_DOUBLE_EQ(m.coefficient, 0.0);
    EXPECT_EQ(m.degree, 111);
}

TEST(ListTest, ListWithZeroCoefficient) {
    Monomial m(0.0, 1, 1, 1);
    List l(m);
    EXPECT_DOUBLE_EQ(l.monom.coefficient, 0.0);
    EXPECT_EQ(l.monom.degree, 111);
}

TEST(MonomialTest, MultipleMonomials) {
    Monomial m1(1.0, 1, 0, 0);
    Monomial m2(2.0, 0, 1, 0);
    Monomial m3(3.0, 0, 0, 1);

    EXPECT_EQ(m1.degree, 100);
    EXPECT_EQ(m2.degree, 10);
    EXPECT_EQ(m3.degree, 1);
}

TEST(ListTest, ListWithMultipleMonomials) {
    Monomial m1(1.0, 1, 0, 0);
    Monomial m2(2.0, 0, 1, 0);
    List l1(m1);
    l1.next = new List(m2);

    EXPECT_DOUBLE_EQ(l1.monom.coefficient, 1.0);
    EXPECT_DOUBLE_EQ(l1.next->monom.coefficient, 2.0);
}

TEST(MonomialTest, DegreeCalculation) {
    Monomial m(5.0, 3, 2, 1);
    EXPECT_EQ(m.degree, 321);
}

TEST(ListTest, ListInitialization) {
    Monomial m(4.0, 2, 2, 2);
    List l(m);
    EXPECT_DOUBLE_EQ(l.monom.coefficient, 4.0);
    EXPECT_EQ(l.monom.degree, 222);
}