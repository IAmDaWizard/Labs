#pragma once
#include <iostream>
#include <memory>

class Base {
    inline static double f = 50.0;

    virtual void print(std::ostream& os) const = 0;

    virtual void read(std::istream& is) = 0;

public:
    static double get_frequency() {
        return f;
    }

    static void set_frequency(double freq) {
        if (std::isfinite(freq) && freq > 0) {
            f = freq;
        }
    }

    virtual ~Base() = default;

    virtual std::unique_ptr<Base> clone() const = 0;

    virtual double metric() const = 0;

    explicit operator double() const {
        return metric();
    }

    bool operator==(const Base& object) const {
        constexpr double eps = 1e-6;
        return std::abs(metric() - object.metric()) < eps;
    }

    friend std::istream& operator>>(std::istream& is, Base& object) {
        object.read(is);
        return is;
    }

    friend std::ostream& operator<<(std::ostream& os, const Base& object) {
        object.print(os);
        return os;
    }
};
