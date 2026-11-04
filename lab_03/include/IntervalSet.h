#ifndef LABS_INTERVALSET_H
#define LABS_INTERVALSET_H
#include <cstddef>

#include "Interval.h"

class IntervalSet {
    std::size_t size_;
    std::size_t capacity_;
    double left;
    double right;
    Interval* data_;

public:
    IntervalSet();

    IntervalSet(const IntervalSet& other);

    IntervalSet(IntervalSet&& other) noexcept;

    IntervalSet& operator=(const IntervalSet& other);

    IntervalSet& operator=(IntervalSet&& other) noexcept;

    ~IntervalSet();

    bool add(const Interval& other);

    bool remove(const Interval& other);

    bool contains(const Interval& other) const;

    bool operator()(const Interval& other) const;

    std::size_t size() const;

    bool empty() const;

    IntervalSet& operator+=(const Interval& other);

    IntervalSet& operator-=(const Interval& other);

    IntervalSet operator|(const IntervalSet& other) const;

    IntervalSet operator&(const IntervalSet& other) const;

    IntervalSet operator-(const IntervalSet& other) const;

    bool operator==(const IntervalSet& other) const;

    bool operator!=(const IntervalSet& other) const;

    friend std::ostream& operator<<(std::ostream& os, const IntervalSet& other);
};

#endif  // LABS_INTERVALSET_H
