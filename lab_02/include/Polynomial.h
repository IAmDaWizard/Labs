#ifndef LABS_POLYNOMIAL_H
#define LABS_POLYNOMIAL_H
#include <iostream>
#pragma once


class Polynomial {
    double *coeff;
    int degree;

    void trim();

public:
    Polynomial();

    Polynomial(const double *coefficients, int degree);


    ~Polynomial();

    Polynomial(const Polynomial &other);

    Polynomial(Polynomial &&other) noexcept;

    Polynomial &operator=(const Polynomial &other);

    Polynomial &operator=(Polynomial &&other) noexcept;


    void add(const Polynomial &other);

    void mul(const Polynomial &other);

    double evaluate(double x) const;

    void print(std::ostream &os) const;

    Polynomial derivative() const;

    Polynomial integral() const;
};


#endif //LABS_POLYNOMIAL_H
