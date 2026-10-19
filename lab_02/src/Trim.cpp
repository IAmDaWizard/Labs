#include "../include/Polynomial.h"

void Polynomial::trim() {
    while (degree >= 0 and coeff[degree] == 0) {
        degree--;
    }
    if (degree == -1) {
        delete[] coeff;
        coeff = nullptr;
    }
}
