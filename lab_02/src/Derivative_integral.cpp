#include "../include/Polynomial.h"

Polynomial Polynomial::derivative() const {
    Polynomial der = Polynomial();
    if (degree <= 0) {
        return der;
    }
    der.degree = degree - 1;
    double* der_coeff = new double[degree];
    for (int i = 1; i < degree + 1; i++) {
        der_coeff[i - 1] = coeff[i] * i;
    }
    der.coeff = der_coeff;
    return der;
}

Polynomial Polynomial::integral() const {
    Polynomial integral = Polynomial();
    if (degree < 0) {
        return integral;
    }
    integral.degree = degree + 1;
    double* int_coeff = new double[degree + 2];
    int_coeff[0] = 0;
    for (int i = 0; i < degree + 1; i++) {
        int_coeff[i + 1] = coeff[i] / (i + 1);
    }
    integral.coeff = int_coeff;
    return integral;
}
