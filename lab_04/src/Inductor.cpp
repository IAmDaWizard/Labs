#include <numbers>

#include "Interface.cpp"

class Inductor : public Base {
    double L;
    bool air_core;

    void print(std::ostream& os) const override {
        os << "Inductor: L=" << L << " H air_core=" << air_core << '\n';
    }

    void read(std::istream& is) override {
        double l;
        bool air;
        if (!(is >> l >> air)) {
            return;
        }
        if (std::isfinite(l) && l > 0) {
            L = l;
        }
        air_core = air;
    }

public:
    Inductor() : L(1e-3), air_core(true) {}

    Inductor(double l, bool air) : L(1e-3), air_core(air) {
        if (std::isfinite(l) && l > 0) {
            L = l;
        }
    }

    double metric() const override {
        return 2 * std::numbers::pi * get_frequency() * L;
    }

    bool isAirCore() const {
        return air_core;
    }

    std::unique_ptr<Base> clone() const override {
        return std::make_unique<Inductor>(*this);
    }
};
