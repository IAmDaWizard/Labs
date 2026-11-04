#include "../include/Interval.h"

#include <ostream>

Interval::Interval() : left(0), right(0) {}

Interval::Interval(double left_, double right_) : left(left_), right(right_) {
    if (left > right) {
        throw std::invalid_argument("Left bound is bigger than right one!");
    }
}

bool Interval::operator==(const Interval& other) const {
    return left == other.left && right == other.right;
}

bool Interval::operator<(const Interval& other) const {
    if (left != other.left) {
        return left < other.left;
    }
    return right < other.right;
}

Interval& Interval::operator=(const Interval& other) noexcept {
    left = other.left;
    right = other.right;
    return *this;
}

double Interval::get_left() const noexcept {
    return left;
}

double Interval::get_right() const noexcept {
    return right;
}

std::ostream& operator<<(std::ostream& os, const Interval& interval) {
    os << '[' << interval.left << ", " << interval.right << ']';
    return os;
}
