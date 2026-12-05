#pragma once
#include <stdexcept>

class Capacity {
public:
    explicit Capacity(int value = 0) : value_(value) {
        if (value_ < 0) throw std::invalid_argument("Capacity must be non-negative");
    }

    int getValue() const { return value_; }

    void setValue(int value) {
        if (value < 0) throw std::invalid_argument("Capacity must be non-negative");
        value_ = value;
    }

private:
    int value_;
};