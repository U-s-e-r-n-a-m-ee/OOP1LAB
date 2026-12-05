#pragma once
#include <stdexcept>

class EnergyConsumption {
public:
    explicit EnergyConsumption(double value = 0.0) : value_(value) {
        if (value_ < 0.0) throw std::invalid_argument("Energy consumption must be non-negative");
    }

    double getValue() const { return value_; }

    void setValue(double value) {
        if (value < 0.0) throw std::invalid_argument("Energy consumption must be non-negative");
        value_ = value;
    }

private:
    double value_;
};