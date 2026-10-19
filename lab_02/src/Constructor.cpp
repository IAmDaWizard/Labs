#include "../include/Polynomial.h"

Polynomial::Polynomial() : coeff(nullptr), degree(-1) {}

Polynomial::Polynomial(const double* coefficients, int degree) : coeff(nullptr), degree(degree) {
    if (degree >= 0) {
        coeff = new double[degree + 1];
        for (int i = 0; i <= degree; i++) {
            coeff[i] = coefficients[i];
        }
    }
    trim();
}
