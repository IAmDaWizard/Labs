#include <gtest/gtest.h>
#include "../include/Polynomial.h"

TEST(PolynomialConstructors, DefaultConstructor) {
    Polynomial p;
    EXPECT_DOUBLE_EQ(p.evaluate(0), 0);
    EXPECT_DOUBLE_EQ(p.evaluate(10), 0);
    std::ostringstream os;
    p.print(os);
    EXPECT_EQ(os.str(), "0");
}

TEST(PolynomialConstructors, CoefficientsConstructor) {
    double coeff[] = {1, 2, 3};
    Polynomial p(coeff, 2);
    EXPECT_DOUBLE_EQ(p.evaluate(0), 1);
    EXPECT_DOUBLE_EQ(p.evaluate(1), 6);
    EXPECT_DOUBLE_EQ(p.evaluate(2), 17);
}

TEST(PolynomialConstructors, CopyConstructor) {
    double coeff[] = {1, 2, 3};
    Polynomial original(coeff, 2);
    Polynomial copy(original);
    double other_coeff[] = {5};
    Polynomial other(other_coeff, 0);
    original.add(other);
    EXPECT_DOUBLE_EQ(copy.evaluate(1), 6);
    EXPECT_DOUBLE_EQ(original.evaluate(1), 11);
}

TEST(PolynomialConstructors, MoveConstructor) {
    double coeff[] = {1, 2, 3};
    Polynomial original(coeff, 2);
    Polynomial moved(std::move(original));
    EXPECT_DOUBLE_EQ(moved.evaluate(2), 17);
    EXPECT_DOUBLE_EQ(original.evaluate(2), 0);
}