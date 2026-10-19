#include <gtest/gtest.h>
#include "../include/Polynomial.h"

TEST(PolynomialOperations, Addition) {
    double first_coeff[] = {1, 2};
    double second_coeff[] = {0, 1, 1};
    Polynomial first(first_coeff, 1);
    Polynomial second(second_coeff, 2);
    first.add(second);
    EXPECT_DOUBLE_EQ(first.evaluate(0), 1);
    EXPECT_DOUBLE_EQ(first.evaluate(1), 5);
    EXPECT_DOUBLE_EQ(first.evaluate(2), 11);
    Polynomial empty;
    first.add(empty);
    EXPECT_DOUBLE_EQ(first.evaluate(2), 11);
}

TEST(PolynomialOperations, Multiplication) {
    double first_coeff[] = {1, 2};
    double second_coeff[] = {0, 1, 1};
    Polynomial first(first_coeff, 1);
    Polynomial second(second_coeff, 2);
    first.mul(second);
    EXPECT_DOUBLE_EQ(first.evaluate(0), 0);
    EXPECT_DOUBLE_EQ(first.evaluate(1), 6);
    EXPECT_DOUBLE_EQ(first.evaluate(2), 30);
    Polynomial empty;
    first.mul(empty);
    EXPECT_DOUBLE_EQ(first.evaluate(2), 0);
}

TEST(PolynomialOperations, EvaluationAndPrinting) {
    double coeff[] = {1, -2, 3};
    Polynomial p(coeff, 2);
    EXPECT_DOUBLE_EQ(p.evaluate(0), 1);
    EXPECT_DOUBLE_EQ(p.evaluate(1), 2);
    EXPECT_DOUBLE_EQ(p.evaluate(2), 9);
    EXPECT_DOUBLE_EQ(p.evaluate(-1), 6);
    std::ostringstream os;
    p.print(os);
    EXPECT_EQ(os.str(), "1-2*x+3*x^2");
}

TEST(PolynomialOperations, DerivativeAndIntegral) {
    double coeff[] = {1, 2, 3};
    Polynomial p(coeff, 2);
    Polynomial derivative = p.derivative();
    EXPECT_DOUBLE_EQ(derivative.evaluate(0), 2);
    EXPECT_DOUBLE_EQ(derivative.evaluate(1), 8);
    EXPECT_DOUBLE_EQ(derivative.evaluate(2), 14);
    Polynomial integral = p.integral();
    EXPECT_DOUBLE_EQ(integral.evaluate(0), 0);
    EXPECT_DOUBLE_EQ(integral.evaluate(1), 3);
    EXPECT_DOUBLE_EQ(integral.evaluate(2), 14);
    Polynomial restored = integral.derivative();
    EXPECT_DOUBLE_EQ(restored.evaluate(0), p.evaluate(0));
    EXPECT_DOUBLE_EQ(restored.evaluate(1), p.evaluate(1));
    EXPECT_DOUBLE_EQ(restored.evaluate(2), p.evaluate(2));
    double constant_coeff[] = {5};
    Polynomial constant(constant_coeff, 0);
    EXPECT_DOUBLE_EQ(constant.derivative().evaluate(3), 0);
    EXPECT_DOUBLE_EQ(constant.integral().evaluate(3), 15);
    Polynomial zero;
    EXPECT_DOUBLE_EQ(zero.derivative().evaluate(3), 0);
    EXPECT_DOUBLE_EQ(zero.integral().evaluate(3), 0);
}
