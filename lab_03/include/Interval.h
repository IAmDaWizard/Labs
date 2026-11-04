#ifndef LABS_INTERVAL_H
#define LABS_INTERVAL_H
#pragma once
#include <iosfwd>

class Interval {
    double left;
    double right;

public:
    Interval();

    Interval(double left_, double right_);

    bool operator==(const Interval& other) const;

    bool operator<(const Interval& other) const;

    Interval& operator=(const Interval& other) noexcept;

    double get_left() const noexcept;

    double get_right() const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const Interval& interval);
};

#endif  // LABS_INTERVAL_H
