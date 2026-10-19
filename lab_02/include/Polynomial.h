#ifndef LABS_POLYNOMIAL_H
#define LABS_POLYNOMIAL_H
#include <iostream>
#pragma once


class Constructor {
    double *coeff;
    int degree;
    void trim();

public:
    Constructor();

    Constructor(double *coefficients, int degree);


    ~Constructor();

    Constructor(const Constructor &other);

    Constructor(Constructor &&other) noexcept;

    Constructor &operator=(const Constructor &other);

    Constructor &operator=(Constructor &&other) noexcept;


    void add(const Constructor &other);

    void mul(const Constructor &other);

    double evaluate(double x);

    void print(std::ostream &os);

    Constructor derivative();

    Constructor integral();
};


#endif //LABS_POLYNOMIAL_H
