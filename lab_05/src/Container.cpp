#include <memory>
#pragma once
#include "Flight.cpp"

class Container {
    std::unique_ptr<std::weak_ptr<Flight>[]> cont;
    std::size_t size;
    std::size_t capacity;

public:
    Container() : cont(std::make_unique<std::weak_ptr<Flight>[]>(5)), size(0), capacity(5) {
    }

    Container(const Container &other) : cont({}), size(other.size), capacity(other.capacity) {
        std::unique_ptr<std::weak_ptr<Flight>[]> newc = std::make_unique<std::weak_ptr<Flight>[]>(other.capacity);
        for (std::size_t i = 0; i < other.size; i++) {
            newc[i] = other.cont[i];
        }
        cont = std::move(newc);
    }

    Container(Container &&other) noexcept : cont(std::move(other.cont)), size(other.size), capacity(other.capacity) {
        other.size = 0;
        other.capacity = 0;
    }

    ~Container() {
        cont.reset();
    }

    void swap(Container &other) noexcept {
        std::swap(cont, other.cont);
        std::swap(size, other.size);
        std::swap(capacity, other.capacity);
    }

    Container &operator=(Container other) {
        swap(other);
        return *this;
    }

    void push_back(const std::weak_ptr<Flight> &other) {
        if (size == capacity) {
            std::size_t newc = capacity ? capacity * 2 : 5;
            std::unique_ptr<std::weak_ptr<Flight>[]> new_cont = std::make_unique<std::weak_ptr<Flight>[]>(newc);
            for (std::size_t i = 0; i < size; i++) {
                new_cont[i] = cont[i];
            }
            cont = std::move(new_cont);
            capacity = newc;
        }
        cont[size] = std::weak_ptr<Flight>(other);
        ++size;
    }

    std::weak_ptr<Flight> operator[](std::size_t index) const {
        if (index < size) return cont[index];
        throw std::out_of_range("invalid index\n");
    }

    std::size_t get_size() const {
        return size;
    }

    std::size_t get_capacity() const {
        return capacity;
    }

    bool empty() const {
        return !size;
    }
};
