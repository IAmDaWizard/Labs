#include <numbers>

#include "Interface.cpp"

class Capacitor : public Base {
    double C;
    bool polar;

    void print(std::ostream& os) const override {
        os << "Capacitor: C=" << C << "F polar=" << polar << '\n';
    }

    void read(std::istream& is) override {
        double c;
        bool pol;
        if (!(is >> c >> pol)) {
            return;
        }
        if (c > 0) {
            C = c;
        }
        polar = pol;
    }

public:
    Capacitor() : C(1e-6), polar(true) {}

    Capacitor(double c, bool pol) : C(1e-6), polar(pol) {
        if (c > 0) {
            C = c;
        }
    }

    std::unique_ptr<Base> clone() const override {
        return std::make_unique<Capacitor>(*this);
    }

    double metric() const override {
        return 1 / (2 * std::numbers::pi * get_frequency() * C);
    }

    bool isElectrolytic() const {
        return polar;
    }
};
