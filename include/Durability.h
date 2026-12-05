#pragma once
#include <ciso646>
#include <stdexcept>
#include <algorithm>

class Durability {
public:
    explicit Durability(int maxValue) : current_(maxValue), max_(maxValue) {
        if (max_ <= 0) throw std::invalid_argument("Max durability must be positive");
    }

    Durability(int maxValue, int currentValue) : current_(currentValue), max_(maxValue) {
        if (max_ <= 0) throw std::invalid_argument("Max durability must be positive");
        if (current_ < 0 or current_ > max_) throw std::invalid_argument("Current durability out of range");
    }

    int getCurrent() const { return current_; }
    int getMax() const { return max_; }

    void damage(int amount) {
        if (amount < 0) throw std::invalid_argument("Damage must be non-negative");
        current_ = std::max(0, current_ - amount);
    }

    void repair(int amount) {
        if (amount < 0) throw std::invalid_argument("Repair must be non-negative");
        current_ = std::min(max_, current_ + amount);
    }

    void setCurrent(int value) {
        if (value < 0 or value > max_) throw std::invalid_argument("Current durability out of range");
        current_ = value;
    }

private:
    int current_;
    int max_;
};