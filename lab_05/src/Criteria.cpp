#pragma once
#include "Flight.cpp"

class Base {
public:
    virtual bool matches(const Flight &flight) const = 0;

    virtual ~Base() = default;
};


class FlightCriterion : public Base {
    std::string city;
    std::chrono::sys_seconds lo;
    std::chrono::sys_seconds hi;

public:
    FlightCriterion(const FlightCriterion &other) : city(other.city), lo(other.lo), hi(other.hi) {
    }

    FlightCriterion(std::string &town, std::chrono::sys_seconds low, std::chrono::sys_seconds high) : city(town),
        lo(low), hi(high) {
    }

    FlightCriterion(FlightCriterion &&other) noexcept : city(std::move(other.city)), lo(other.lo), hi(other.hi) {
        other.city.clear();
        other.lo = {};
        other.hi = {};
    }

    void swap(FlightCriterion &other) noexcept {
        std::swap(city, other.city);
        std::swap(lo, other.lo);
        std::swap(hi, other.hi);
    }

    FlightCriterion &operator=(FlightCriterion other) {
        swap(other);
        return *this;
    }

    bool matches(const Flight &flight) const override {
        if (flight.town() == city && flight.time() < hi && lo <= flight.time()) return true;
        return false;
    }

    ~FlightCriterion() override = default;
};


class AllCriterion : public Base {
public:
    bool matches(const Flight &flight) const override {
        return true;
    }

    ~AllCriterion() override = default;
};
