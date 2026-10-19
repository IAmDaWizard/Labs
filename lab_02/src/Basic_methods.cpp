#include <cmath>

#include "../include/Polynomial.h"

void Polynomial::add(const Polynomial& other) {
    if (other.degree < 0) {
        return;
    }
    if (degree < 0) {
        *this = other;
        return;
    }
    int min = other.degree < degree ? other.degree : degree;
    if (min == degree) {
        double* new_coeff = new double[other.degree + 1];
        for (int i = 0; i < min + 1; i++) {
            new_coeff[i] = coeff[i] + other.coeff[i];
        }
        for (int i = min + 1; i < other.degree + 1; i++) {
            new_coeff[i] = other.coeff[i];
        }
        delete[] coeff;
        coeff = new_coeff;
    } else {
        for (int i = 0; i < min + 1; i++) {
            coeff[i] += other.coeff[i];
        }
    }
    degree = other.degree > degree ? other.degree : degree;
    trim();
}

void Polynomial::mul(const Polynomial& other) {
    if (other.degree < 0 || degree < 0) {
        delete[] coeff;
        degree = -1;
        coeff = nullptr;
        return;
    }
    int new_degree = other.degree + degree;
    double* new_coeff = new double[new_degree + 1];
    for (int i = 0; i < new_degree + 1; i++) {
        double sum{};
        for (int j = 0; j <= i; j++) {
            double first{}, second{};
            if (degree >= j) {
                first = coeff[j];
            }
            if (other.degree >= i - j) {
                second = other.coeff[i - j];
            }
            sum += first * second;
        }
        new_coeff[i] = sum;
    }
    delete[] coeff;
    coeff = new_coeff;
    degree = new_degree;
    trim();
}

double Polynomial::evaluate(double x) const {
    double sum{};
    for (int i = 0; i < degree + 1; i++) {
        sum += coeff[i] * std::pow(x, i);
    }
    return sum;
}

void Polynomial::print(std::ostream& os) const {
    if (degree < 0) {
        os << 0;
        return;
    }
    bool first = true;
    for (int i = 0; i < degree + 1; i++) {
        if (coeff[i] == 0) {
            continue;
        }
        if (!first && coeff[i] > 0) {
            os << '+';
        }
        if (i == 0) {
            os << coeff[i];
        } else if (i == 1) {
            os << coeff[i] << "*x";
        } else {
            os << coeff[i] << "*x^" << i;
        }
        first = false;
    }
}
