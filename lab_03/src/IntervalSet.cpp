#include "../include/IntervalSet.h"

#include <algorithm>
#include <ostream>

IntervalSet::IntervalSet() : size_(0), capacity_(44), left(0), right(0), data_(nullptr) {
    Interval* new_data_ = new Interval[44];
    data_ = new_data_;
}

IntervalSet::IntervalSet(const IntervalSet& other)
    : size_(other.size_), capacity_(other.capacity_), left(other.left), right(other.right), data_(nullptr) {
    Interval* new_data_ = new Interval[other.capacity_];
    for (std::size_t i = 0; i < other.size_; i++) {
        new_data_[i] = other.data_[i];
    }
    data_ = new_data_;
}

IntervalSet::IntervalSet(IntervalSet&& other) noexcept
    : size_(other.size_), capacity_(other.capacity_), left(other.left), right(other.right), data_(other.data_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    other.left = 0;
    other.right = 0;
}

IntervalSet& IntervalSet::operator=(const IntervalSet& other) {
    if (this == &other) {
        return *this;
    }

    IntervalSet temp(other);

    std::swap(data_, temp.data_);
    std::swap(size_, temp.size_);
    std::swap(capacity_, temp.capacity_);
    std::swap(left, temp.left);
    std::swap(right, temp.right);

    return *this;
}

IntervalSet& IntervalSet::operator=(IntervalSet&& other) noexcept {
    if (this == &other) {
        return *this;
    }
    delete[] data_;
    data_ = other.data_;
    size_ = other.size_;
    capacity_ = other.capacity_;
    left = other.left;
    right = other.right;
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
    other.left = 0;
    other.right = 0;
    return *this;
}

IntervalSet::~IntervalSet() {
    delete[] data_;
}

bool IntervalSet::add(const Interval& other) {
    double left = other.get_left();
    double right = other.get_right();

    std::size_t i = 0;
    while (i < size_ && data_[i].get_right() < left) {
        i++;
    }

    std::size_t start = i;

    while (i < size_ && data_[i].get_left() <= right) {
        left = std::min(left, data_[i].get_left());
        right = std::max(right, data_[i].get_right());
        i++;
    }

    if (i == start + 1 && data_[start].get_left() == left && data_[start].get_right() == right) {
        return false;
    }

    std::size_t removed = i - start;
    std::size_t new_size = size_ - removed + 1;

    if (new_size > capacity_) {
        std::size_t new_capacity_ = capacity_ == 0 ? 1 : capacity_ * 2;
        while (new_capacity_ < new_size) {
            new_capacity_ *= 2;
        }

        Interval* new_data_ = new Interval[new_capacity_];

        for (std::size_t j = 0; j < start; j++) {
            new_data_[j] = data_[j];
        }

        new_data_[start] = Interval(left, right);

        for (std::size_t j = i; j < size_; j++) {
            new_data_[start + 1 + j - i] = data_[j];
        }

        delete[] data_;
        data_ = new_data_;
        capacity_ = new_capacity_;
    } else {
        if (i == start) {
            for (std::size_t j = size_; j > start; j--) {
                data_[j] = data_[j - 1];
            }
        } else {
            for (std::size_t j = i; j < size_; j++) {
                data_[start + 1 + j - i] = data_[j];
            }
        }

        data_[start] = Interval(left, right);
    }

    size_ = new_size;
    return true;
}

bool IntervalSet::remove(const Interval& other) {
    IntervalSet result;
    bool changed = false;
    double left = other.get_left();
    double right = other.get_right();
    for (std::size_t i = 0; i < size_; i++) {
        double a = data_[i].get_left();
        double b = data_[i].get_right();
        if (b < left || a > right) {
            result.add(data_[i]);
        } else {
            changed = true;

            if (a < left) {
                result.add(Interval(a, left));
            }

            if (b > right) {
                result.add(Interval(right, b));
            }
        }
    }
    if (changed) {
        *this = std::move(result);
    }
    return changed;
}

bool IntervalSet::contains(const Interval& other) const {
    for (std::size_t i = 0; i < size_; i++) {
        if (data_[i].get_left() <= other.get_left() && data_[i].get_right() >= other.get_right()) {
            return true;
        }
    }
    return false;
}

bool IntervalSet::operator()(const Interval& other) const {
    return contains(other);
}

std::size_t IntervalSet::size() const {
    return size_;
}

bool IntervalSet::empty() const {
    return !size_;
}

IntervalSet& IntervalSet::operator+=(const Interval& other) {
    add(other);
    return *this;
}

IntervalSet& IntervalSet::operator-=(const Interval& other) {
    remove(other);
    return *this;
}

bool IntervalSet::operator==(const IntervalSet& other) const {
    if (size_ != other.size_) {
        return false;
    }
    for (std::size_t i = 0; i < size_; i++) {
        if (!(data_[i] == other.data_[i])) {
            return false;
        }
    }
    return true;
}

bool IntervalSet::operator!=(const IntervalSet& other) const {
    return !(*this == other);
}

IntervalSet IntervalSet::operator|(const IntervalSet& other) const {
    IntervalSet result(*this);
    for (std::size_t i = 0; i < other.size_; i++) {
        result.add(other.data_[i]);
    }
    return result;
}

IntervalSet IntervalSet::operator&(const IntervalSet& other) const {
    IntervalSet result;

    for (std::size_t i = 0; i < size_; i++) {
        for (std::size_t j = 0; j < other.size_; j++) {
            double left = std::max(data_[i].get_left(), other.data_[j].get_left());
            double right = std::min(data_[i].get_right(), other.data_[j].get_right());

            if (left <= right) {
                result.add(Interval(left, right));
            }
        }
    }
    return result;
}

IntervalSet IntervalSet::operator-(const IntervalSet& other) const {
    IntervalSet result(*this);
    for (std::size_t i = 0; i < other.size_; i++) {
        result.remove(other.data_[i]);
    }
    return result;
}

std::ostream& operator<<(std::ostream& os, const IntervalSet& other) {
    os << "{ ";
    for (std::size_t i = 0; i < other.size_; i++) {
        if (i > 0) {
            os << ", ";
        }
        os << '(' << other.data_[i].get_left() << ", " << other.data_[i].get_right() << ')';
    }
    os << " }";
    return os;
}
