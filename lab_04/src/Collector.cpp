#include "Interface.cpp"

class Collector {
    Base** data;
    std::size_t size;
    std::size_t capacity;

public:
    Collector() : data(new Base*[5]{}), size(0), capacity(5) {}

    Collector(const Collector& other) : data(new Base*[other.capacity]), size(0), capacity(other.capacity) {
        try {
            for (; size < other.size; size++) {
                data[size] = other.data[size]->clone().release();
            }
        } catch (...) {
            for (unsigned long i = 0; i < size; i++) {
                delete data[i];
            }
            delete[] data;
            throw;
        }
    }

    Collector(Collector&& other) noexcept : data(other.data), size(other.size), capacity(other.capacity) {
        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;
    }

    ~Collector() {
        for (unsigned long i = 0; i < size; i++) {
            delete data[i];
        }
        delete[] data;
    }

    void swap(Collector& other) noexcept {
        std::swap(capacity, other.capacity);
        std::swap(data, other.data);
        std::swap(size, other.size);
    }

    Collector& operator=(Collector other) {
        swap(other);
        return *this;
    }

    void add(Base* other) {
        if (!other) {
            return;
        }
        if (size == capacity) {
            std::size_t new_capacity = capacity ? capacity * 2 : 5;
            Base** new_d = new Base*[new_capacity];
            for (unsigned long i = 0; i < size; i++) {
                new_d[i] = data[i];
            }
            capacity = new_capacity;
            delete[] data;
            data = new_d;
        }
        for (unsigned long i = 0; i < size; i++) {
            if (data[i] == other) {
                return;
            }
        }
        data[size] = other;
        ++size;
    }

    std::size_t len() const {
        return size;
    }

    const Base& operator[](unsigned long index) const {
        if (index >= size) {
            throw std::out_of_range("Invalid index\n");
        }
        return *data[index];
    }

    Base& operator[](unsigned long index) {
        if (index >= size) {
            throw std::out_of_range("Invalid index\n");
        }
        return *data[index];
    }

    double sum_metrics() const {
        double total = 0;
        for (unsigned long i = 0; i < size; i++) {
            total += data[i]->metric();
        }
        return total;
    }

    void remove(Base* other) {
        if (!other) {
            return;
        }
        unsigned long i{};
        for (; i < size; i++) {
            if (data[i] == other) {
                delete data[i];
                for (unsigned long j = i + 1; j < size; j++) {
                    data[j - 1] = data[j];
                }
                --size;
                return;
            }
        }
    }
};
