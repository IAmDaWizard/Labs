#include "../include/Polynomial.h"

Polynomial::~Polynomial() {
    delete[] coeff;
}

Polynomial::Polynomial(const Polynomial& other) : Polynomial(other.coeff, other.degree) {}

Polynomial::Polynomial(Polynomial&& other) noexcept : coeff(other.coeff), degree(other.degree) {
    other.coeff = nullptr;
    other.degree = -1;
}

Polynomial& Polynomial::operator=(const Polynomial& other) {
    if (this == &other) {
        return *this;
    }
    double* new_coeff = nullptr;
    int new_degree = -1;
    if (other.degree > -1) {
        new_coeff = new double[other.degree + 1];
        for (int i = 0; i < other.degree + 1; i++) {
            new_coeff[i] = other.coeff[i];
        }
        new_degree = other.degree;
    }
    delete[] coeff;
    coeff = new_coeff;
    degree = new_degree;
    return *this;
}

Polynomial& Polynomial::operator=(Polynomial&& other) noexcept {
    if (&other == this) {
        return *this;
    }
    delete[] coeff;
    coeff = other.coeff;
    degree = other.degree;
    other.coeff = nullptr;
    other.degree = -1;
    return *this;
}
