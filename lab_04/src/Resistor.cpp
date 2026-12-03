#include "Interface.cpp"

class Resistor : public Base {
    double R;
    double tol;

    void print(std::ostream& os) const override {
        os << "Resistor: R=" << R << " tol=" << tol << "%" << '\n';
    }

    void read(std::istream& is) override {
        double r, t;
        if (!(is >> r >> t)) {
            return;
        }
        if (r >= 0) {
            R = r;
        }
        if (0 <= t && t <= 100) {
            tol = t;
        }
    }

public:
    Resistor() : R(0), tol(0) {}

    Resistor(double r, double t) : R(0), tol(0) {
        if (r >= 0) {
            R = r;
        }
        if (0 <= t && t <= 100) {
            tol = t;
        }
    }

    double tolerance() const {
        return tol;
    }

    std::unique_ptr<Base> clone() const override {
        return std::make_unique<Resistor>(*this);
    }

    double metric() const override {
        return R;
    }
};
