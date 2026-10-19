#include "../include/Polynomial.h"

Polynomial::Polynomial() : coeff(nullptr), degree(-1) {
}

Polynomial::Polynomial(double *coefficients, int degree) : coeff(coefficients), degree(degree) {
}
