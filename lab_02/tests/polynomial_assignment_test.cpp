#include <gtest/gtest.h>
#include "../include/Polynomial.h"

TEST(PolynomialAssignment, CopyAssignment) {
    double first_coeff[] = {1, 2};
    double second_coeff[] = {3, 4, 5};
    Polynomial first(first_coeff, 1);
    Polynomial second(second_coeff, 2);
    first = second;
    EXPECT_DOUBLE_EQ(first.evaluate(2), 31);
    EXPECT_DOUBLE_EQ(second.evaluate(2), 31);
    double extra_coeff[] = {10};
    Polynomial extra(extra_coeff, 0);
    second.add(extra);
    EXPECT_DOUBLE_EQ(first.evaluate(2), 31);
    EXPECT_DOUBLE_EQ(second.evaluate(2), 41);
}

TEST(PolynomialAssignment, MoveAssignment) {
    double first_coeff[] = {1, 2};
    double second_coeff[] = {3, 4, 5};
    Polynomial first(first_coeff, 1);
    Polynomial second(second_coeff, 2);
    first = std::move(second);
    EXPECT_DOUBLE_EQ(first.evaluate(2), 31);
    EXPECT_DOUBLE_EQ(second.evaluate(2), 0);
}

TEST(PolynomialAssignment, SelfAssignment) {
    double coeff[] = {1, 2, 3};
    Polynomial p(coeff, 2);
    p = p;
    EXPECT_DOUBLE_EQ(p.evaluate(2), 17);
    p = std::move(p);
    EXPECT_DOUBLE_EQ(p.evaluate(2), 17);
}

TEST(PolynomialAssignment, EmptyPolynomialAssignment) {
    double coeff[] = {1, 2, 3};
    Polynomial p(coeff, 2);
    Polynomial empty;
    p = empty;
    EXPECT_DOUBLE_EQ(p.evaluate(2), 0);
    empty = Polynomial(coeff, 2);
    EXPECT_DOUBLE_EQ(empty.evaluate(2), 17);
}