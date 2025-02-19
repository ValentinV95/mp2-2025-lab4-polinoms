#include <gtest.h>
#include "polynomial.h"

TEST(PolynomialTest, DefaultConstructor) {
    Polynomial p;
    EXPECT_EQ(p.getHead_(), nullptr);
}

TEST(PolynomialTest, CopyConstructor) {
    Polynomial p;
    p.insert(1.0, 100);
    Polynomial copy = p; 
    EXPECT_NE(copy.getHead_(), nullptr);
    EXPECT_EQ(copy.getHead_()->monom.coefficient, 1.0);
}

TEST(PolynomialTest, InsertFirstMonomial) {
    Polynomial p;
    p.insert(1.0, 100);
    EXPECT_NE(p.getHead_(), nullptr);
    EXPECT_EQ(p.getHead_()->monom.coefficient, 1.0);
    EXPECT_EQ(p.getHead_()->monom.degree, 100);
}

TEST(PolynomialTest, InsertMultipleMonomials) {
    Polynomial p;
    p.insert(1.0, 100);
    p.insert(2.0, 200);
    EXPECT_EQ(p.getHead_()->monom.coefficient, 2.0); 
    EXPECT_EQ(p.getHead_()->next->monom.coefficient, 1.0);
}

TEST(PolynomialTest, InsertNegativeDegree) {
    Polynomial p;
    EXPECT_THROW(p.insert(1.0, -1), std::out_of_range);
}

TEST(PolynomialTest, InsertTooHighDegree) {
    Polynomial p;
    EXPECT_THROW(p.insert(1.0, 1000), std::out_of_range);
}

TEST(PolynomialTest, InsertZeroDegree) {
    Polynomial p;
    p.insert(1.0, 0);
    EXPECT_EQ(p.getHead_()->monom.degree, 0);
}

TEST(PolynomialTest, InsertDifferentDegrees) {
    Polynomial p;
    p.insert(1.0, 200);
    p.insert(2.0, 100);
    p.insert(3.0, 300);
    EXPECT_EQ(p.getHead_()->monom.coefficient, 3.0); 
}

TEST(PolynomialTest, CopyEmptyPolynomial) {
    Polynomial p;
    Polynomial copy = p;
    EXPECT_EQ(copy.getHead_(), nullptr);
}

TEST(PolynomialTest, InsertFractionalCoefficient) {
    Polynomial p;
    p.insert(0.5, 100);
    EXPECT_EQ(p.getHead_()->monom.coefficient, 0.5);
}

TEST(PolynomialTest, InsertLargeCoefficient) {
    Polynomial p;
    p.insert(1e6, 100);
    EXPECT_EQ(p.getHead_()->monom.coefficient, 1e6);
}

TEST(PolynomialTest, InsertSequence) {
    Polynomial p;
    p.insert(1.0, 100);
    p.insert(2.0, 200);
    p.insert(3.0, 150);
    EXPECT_EQ(p.getHead_()->monom.coefficient, 2.0);
    EXPECT_EQ(p.getHead_()->next->monom.coefficient, 3.0); 
    EXPECT_EQ(p.getHead_()->next->next->monom.coefficient, 1.0); 
}

TEST(PolynomialTest, InsertSameDegree) {
    Polynomial p;
    p.insert(1.0, 100);
    p.insert(2.0, 100); 
    EXPECT_EQ(p.getHead_()->next->monom.coefficient, 2.0);
}

TEST(PolynomialTest, InsertZeroCoefficient) {
    Polynomial p;
    p.insert(0.0, 100);
    EXPECT_EQ(p.getHead_()->monom.coefficient, 0.0);
}

TEST(PolynomialTest, LastMonomialNextIsNull) {
    Polynomial p;
    p.insert(1.0, 100);
    p.insert(2.0, 200);
    EXPECT_EQ(p.getHead_()->next->next, nullptr); 
}

TEST(PolynomialTest, CopyDoesNotAffectOriginal) {
    Polynomial p;
    p.insert(1.0, 100);
    Polynomial copy = p;
    copy.insert(2.0, 200);
    EXPECT_EQ(p.getHead_()->next, nullptr);
}

TEST(PolynomialTest, AssignmentSelfAssignment) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    p1 = p1; 
    EXPECT_EQ(p1.getHead_()->monom.coefficient, 5);
}

TEST(PolynomialTest, AssignmentDifferentPolynomials) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2 = p1; 
    EXPECT_EQ(p2.getHead_()->monom.coefficient, 5);
    EXPECT_EQ(p2.getHead_()->next->monom.coefficient, 3);
    EXPECT_EQ(p2.getHead_()->next->next->monom.coefficient, 4);
}

TEST(PolynomialTest, AssignmentClearsPreviousData) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(1, 100); 
    p2 = p1; 
    EXPECT_EQ(p2.getHead_()->monom.coefficient, 5);
    EXPECT_EQ(p2.getHead_()->next->monom.coefficient, 3);
    EXPECT_EQ(p2.getHead_()->next->next->monom.coefficient, 4);
}

TEST(PolynomialTest, AdditionSameDegrees) {
    Polynomial p1;
    Polynomial p2;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    p2.insert(2, 210); 
    p2.insert(1, 120); 
    p2.insert(3, 300); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 8);
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 5);
    EXPECT_EQ(result.getHead_()->next->next->monom.coefficient, 5);
}

TEST(PolynomialTest, AdditionDifferentDegrees) {
    Polynomial p1;
    Polynomial p2;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    p2.insert(2, 469); 
    p2.insert(1, 120); 
    p2.insert(3, 300); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 2);
}

TEST(PolynomialTest, AdditionWithZeroCoefficient) {
    Polynomial p1;
    Polynomial p2;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    p2.insert(0, 300); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5); 
}

TEST(PolynomialTest, AdditionEmptyPolynomials) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial empty;
    Polynomial result = p1 + empty; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5);
}

TEST(PolynomialTest, AdditionMultipleMonomials) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(1, 210); 
    p2.insert(2, 120); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 4);
    EXPECT_EQ(result.getHead_()->next->next->monom.coefficient, 6);
}

TEST(PolynomialTest, AdditionNegativeCoefficients) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(-5, 300); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 3); 
}

TEST(PolynomialTest, AdditionMixedCoefficients) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(5, 300); 
    p2.insert(-5, 120);
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 10);
    EXPECT_EQ(result.getHead_()->next->next->monom.coefficient, -1);
}

TEST(PolynomialTest, AdditionWithNullMonomial) {
    Polynomial p1;
    p1.insert(3, 210);
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial result = p1 + Polynomial(); 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5); 
}

TEST(PolynomialTest, AdditionWithSameMonomials) {
    Polynomial p1;
    p1.insert(3, 210);
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(5, 300); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 10); 
}

TEST(PolynomialTest, AdditionWithDifferentOrder) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300);
    Polynomial p2;
    p2.insert(2, 300); 
    p2.insert(3, 210); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 7);
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 6);
}

TEST(PolynomialTest, AdditionWithEmptyPolynomial) {
    Polynomial empty;
    Polynomial result = empty + empty; 
    EXPECT_EQ(result.getHead_(), nullptr); 
}

TEST(PolynomialTest, AdditionWithSingleMonomial) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(1, 300); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 6); 
}

TEST(PolynomialTest, AdditionWithZeroDegree) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300);
    Polynomial p2;
   p2.insert(0, 0); 
    Polynomial result = p1 +p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5); 
}

TEST(PolynomialTest, AdditionWithNegativeZeroCoefficient) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(-0, 300); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5); 
}

TEST(PolynomialTest, AdditionWithMultipleNegativeMonomials) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(-1, 210); 
    p2.insert(-2, 300);
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 3);
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 2);
}

TEST(PolynomialTest, AdditionWithMixedZeroAndNegative) {
    Polynomial p1;
    p1.insert(3, 210); 
    p1.insert(4, 120); 
    p1.insert(5, 300); 
    Polynomial p2;
    p2.insert(0, 210); 
    p2.insert(-3, 120); 
    Polynomial result = p1 + p2; 
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 3);
    EXPECT_EQ(result.getHead_()->next->next->monom.coefficient, 1);
}

TEST(PolynomialTest, SubtractingTwoEmptyPolynomials) {
    Polynomial p1, p2;
    Polynomial result = p1 - p2;
    EXPECT_EQ(result.getHead_(), nullptr); 
}

TEST(PolynomialTest, SubtractingEmptyFromNonEmpty) {
    Polynomial p1;
    p1.insert(3, 200); 
    Polynomial p2;
    Polynomial result = p1 - p2;
    EXPECT_EQ(result.getHead_()->monom.coefficient, 3);
    EXPECT_EQ(result.getHead_()->monom.degree, 200);
}

TEST(PolynomialTest, SubtractingNonEmptyFromEmpty) {
    Polynomial p1;
    Polynomial p2;
    p2.insert(2, 100); 
    Polynomial result = p1 - p2;
    EXPECT_EQ(result.getHead_()->monom.coefficient, -2);
    EXPECT_EQ(result.getHead_()->monom.degree, 100);
}

TEST(PolynomialTest, SubtractingSamePolynomials) {
    Polynomial p1;
    p1.insert(1, 0);
    Polynomial p2 = p1;
    Polynomial result = p1 - p2;
    EXPECT_EQ(result.getHead_(), nullptr); 
}

TEST(PolynomialTest, SubtractingDifferentDegrees) {
    Polynomial p1;
    p1.insert(5, 200); 
    p1.insert(3, 100); 
    Polynomial p2;
    p2.insert(2, 100); 
    Polynomial result = p1 - p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5);
    EXPECT_EQ(result.getHead_()->monom.degree, 200);
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 1);
    EXPECT_EQ(result.getHead_()->next->monom.degree, 100);
}

TEST(PolynomialTest, SubtractingWithZeroCoefficient) {
    Polynomial p1;
    p1.insert(4, 300); 
    p1.insert(0, 200); 
    Polynomial p2;
    p2.insert(4, 300); 
    Polynomial result = p1 - p2;
    EXPECT_EQ(result.getHead_()->monom.coefficient, 0); 
}

TEST(PolynomialTest, SubtractingNegativeCoefficient) {
    Polynomial p1;
    p1.insert(3, 100); 
    Polynomial p2;
    p2.insert(-2, 100); 
    Polynomial result = p1 - p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5);
    EXPECT_EQ(result.getHead_()->monom.degree, 100);
}

TEST(PolynomialTest, MultiplyingTwoEmptyPolynomials) {
    Polynomial p1, p2;
    Polynomial result = p1 * p2;
    EXPECT_EQ(result.getHead_(), nullptr);
}

TEST(PolynomialTest, MultiplyingEmptyWithNonEmpty) {
    Polynomial p1;
    Polynomial p2;
    p2.insert(2, 100); 
    Polynomial result = p1 * p2;
    EXPECT_EQ(result.getHead_(), nullptr); 
}

TEST(PolynomialTest, MultiplyingNonEmptyWithEmpty) {
    Polynomial p1;
    p1.insert(3, 200); 
    Polynomial p2;
    Polynomial result = p1 * p2;
    EXPECT_EQ(result.getHead_(), nullptr); 
}

TEST(PolynomialTest, MultiplyingTwoMonomials) {
    Polynomial p1;
    p1.insert(2, 100); 
    Polynomial p2;
    p2.insert(3, 200); 
    Polynomial result = p1 * p2;
    EXPECT_EQ(result.getHead_()->monom.coefficient, 6);
    EXPECT_EQ(result.getHead_()->monom.degree, 300);
}

TEST(PolynomialTest, MultiplyingPolynomialByScalar) {
    Polynomial p1;
    p1.insert(1, 0); 
    p1.insert(2, 100); 
    Polynomial result = p1 * 3; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 6);
    EXPECT_EQ(result.getHead_()->monom.degree, 100);
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 3);
    EXPECT_EQ(result.getHead_()->next->monom.degree, 0);
}

TEST(PolynomialTest, MultiplyingPolynomialWithZero) {
    Polynomial p1;
    p1.insert(1, 0);
    Polynomial p2;
    p2.insert(0, 100); 
    Polynomial result = p1 * p2;
    EXPECT_EQ(result.getHead_(), nullptr); 
}

TEST(PolynomialTest, MultiplyingPolynomialWithNegativeCoefficient) {
    Polynomial p1;
    p1.insert(2, 100); 
    Polynomial p2;
    p2.insert(-3, 200); 
    Polynomial result = p1 * p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, -6);
    EXPECT_EQ(result.getHead_()->monom.degree, 300);
}

TEST(PolynomialTest, MultiplyingPolynomialsWithDifferentDegrees) {
    Polynomial p1;
    p1.insert(1, 0); 
    p1.insert(2, 100); 
    Polynomial p2;
    p2.insert(3, 200); 
    Polynomial result = p1 * p2; 
    EXPECT_EQ(result.getHead_()->monom.coefficient, 6);
    EXPECT_EQ(result.getHead_()->monom.degree, 300);
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 3);
    EXPECT_EQ(result.getHead_()->next->monom.degree, 200);
}

TEST(PolynomialTest, MultiplyingPolynomialsWithZeroResult) {
    Polynomial p1;
    p1.insert(1, 0); 
    Polynomial p2;
    p2.insert(0, 100); 
    Polynomial result = p1 * p2;
    EXPECT_EQ(result.getHead_(), nullptr); 
}

TEST(PolynomialTest, MultiplyingPolynomialsWithHighDegree) {
    Polynomial p1;
    p1.insert(1, 900); 
    Polynomial p2;
    p2.insert(1, 900); 
    ASSERT_THROW(Polynomial result = p1 * p2, std::out_of_range); 
}

TEST(PolynomialTest, EmptyPolynomial) {
    Polynomial p;
    Polynomial result = p.combineLikeMonomials();
    EXPECT_EQ(result.getHead_(), nullptr);
}

TEST(PolynomialTest, SingleMonomial) {
    Polynomial p;
    p.insert(3, 200); 
    Polynomial result = p.combineLikeMonomials();
    EXPECT_EQ(result.getHead_()->monom.coefficient, 3);
    EXPECT_EQ(result.getHead_()->monom.degree, 200);
}

TEST(PolynomialTest, TwoLikeMonomials) {
    Polynomial p;
    p.insert(2, 100); 
    p.insert(3, 100); 
    Polynomial result = p.combineLikeMonomials();
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5);
    EXPECT_EQ(result.getHead_()->monom.degree, 100);
}

TEST(PolynomialTest, DifferentDegrees) {
    Polynomial p;
    p.insert(1, 0); 
    p.insert(2, 100); 
    Polynomial result = p.combineLikeMonomials();
    EXPECT_EQ(result.getHead_()->monom.coefficient, 2);
    EXPECT_EQ(result.getHead_()->monom.degree, 100); 
    EXPECT_EQ(result.getHead_()->next->monom.coefficient, 1);
    EXPECT_EQ(result.getHead_()->next->monom.degree, 0);
}

TEST(PolynomialTest, SumZero) {
    Polynomial p;
    p.insert(4, 200); 
    p.insert(-4, 200); 
    Polynomial result = p.combineLikeMonomials();
    EXPECT_EQ(result.getHead_(), nullptr);
}

TEST(PolynomialTest, MultipleMonomialsWithZeroCoefficient) {
    Polynomial p;
    p.insert(5, 300); 
    p.insert(-2, 200); 
    p.insert(2, 200); 
    Polynomial result = p.combineLikeMonomials();
    EXPECT_EQ(result.getHead_()->monom.coefficient, 5);
    EXPECT_EQ(result.getHead_()->monom.degree, 300);
}

TEST(PolynomialTest, NegativeCoefficients) {
    Polynomial p;
    p.insert(-1, 100); 
    p.insert(-2, 100); 
    Polynomial result = p.combineLikeMonomials();
    EXPECT_EQ(result.getHead_()->monom.coefficient, -3);
    EXPECT_EQ(result.getHead_()->monom.degree, 100);
}
