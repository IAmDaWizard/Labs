#include <string>
#pragma once

class Flight {
    std::string number;
    std::string city;
    std::chrono::sys_seconds departure_time;
    double price;
    inline static std::size_t alive_count{};

public:
    bool operator<(const Flight &other) const {
        return departure_time < other.departure_time;
    }

    bool operator==(const Flight &other) const {
        return !(departure_time < other.departure_time) && !(other.departure_time < departure_time);
    }

    Flight(std::string num, std::string town, std::chrono::sys_seconds time, double cost) : number(std::move(num)),
        city(std::move(town)),
        departure_time(time), price(cost) {
        if (!std::isfinite(cost) || cost < 0) throw std::invalid_argument("Invalid flight price\n");
        ++alive_count;
    }

    Flight(const Flight &other) = delete;

    Flight(Flight &&other) noexcept = delete;

    ~Flight() {
        --alive_count;
    }

    std::string town() const {
        return city;
    }

    std::string num() const {
        return number;
    }

    std::chrono::sys_seconds time() const {
        return departure_time;
    }

    double cost() const {
        return price;
    }

    static std::size_t count_al() {
        return alive_count;
    }
};
