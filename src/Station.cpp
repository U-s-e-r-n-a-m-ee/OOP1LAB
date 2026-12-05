#include "Station.h"
#include <ciso646>
#include <stdexcept>
#include <utility>

Station::Station(int maxModules) : maxModules_(maxModules) {
    if (maxModules_ <= 0) throw std::invalid_argument("Max modules must be positive");
}

Station::Station(const Station& other) : maxModules_(other.maxModules_) {
    modules_.reserve(other.modules_.size());
    for (const auto& module : other.modules_) {
        modules_.push_back(module->clone());
    }
}

Station& Station::operator=(const Station& other) {
    if (this != &other) {
        Station tmp(other);
        std::swap(maxModules_, tmp.maxModules_);
        modules_.swap(tmp.modules_);
    }
    return *this;
}

void Station::addModule(std::unique_ptr<Module> module) {
    if (!module) throw std::invalid_argument("Module must not be null");
    if (static_cast<int>(modules_.size()) >= maxModules_) {
        throw std::length_error("Station module limit reached");
    }
    for (const auto& existing : modules_) {
        if (existing->getId() == module->getId()) {
            throw std::invalid_argument("Duplicate module id");
        }
    }
    module->moveToIndex(static_cast<int>(modules_.size()));
    modules_.push_back(std::move(module));
}

void Station::addModule(const Module& module) {
    addModule(module.clone());
}

void Station::removeById(int id) {
    for (std::size_t i = 0; i < modules_.size(); ++i) {
        if (modules_[i]->getId() == id) {
            removeByIndex(static_cast<int>(i));
            return;
        }
    }
    throw std::out_of_range("Module id not found");
}

void Station::removeByIndex(int index) {
    checkIndex(index);
    modules_.erase(modules_.begin() + index);
    updatePositions();
}

Module& Station::findById(int id) {
    for (auto& module : modules_) {
        if (module->getId() == id) return *module;
    }
    throw std::out_of_range("Module id not found");
}

const Module& Station::findById(int id) const {
    for (const auto& module : modules_) {
        if (module->getId() == id) return *module;
    }
    throw std::out_of_range("Module id not found");
}

void Station::moveModule(int fromIndex, int toIndex) {
    checkIndex(fromIndex);
    checkIndex(toIndex);
    if (fromIndex == toIndex) return;

    std::unique_ptr<Module> tmp = std::move(modules_[fromIndex]);
    modules_.erase(modules_.begin() + fromIndex);
    modules_.insert(modules_.begin() + toIndex, std::move(tmp));
    updatePositions();
}

int Station::size() const {
    return static_cast<int>(modules_.size());
}

int Station::getMaxModules() const {
    return maxModules_;
}

void Station::updatePositions() {
    for (std::size_t i = 0; i < modules_.size(); ++i) {
        modules_[i]->moveToIndex(static_cast<int>(i));
    }
}

void Station::checkIndex(int index) const {
    if (index < 0 or index >= static_cast<int>(modules_.size())) {
        throw std::out_of_range("Index out of range");
    }
}

Station::Iterator::Iterator(Station* station, std::size_t index)
    : station_(station), index_(index) {
}

Station::Iterator::reference Station::Iterator::operator*() const {
    return *station_->modules_[index_];
}

Station::Iterator::pointer Station::Iterator::operator->() const {
    return station_->modules_[index_].get();
}

Station::Iterator& Station::Iterator::operator++() {
    ++index_;
    return *this;
}

Station::Iterator Station::Iterator::operator++(int) {
    Iterator tmp = *this;
    ++(*this);
    return tmp;
}

bool Station::Iterator::operator==(const Iterator& other) const {
    return station_ == other.station_ and index_ == other.index_;
}

bool Station::Iterator::operator!=(const Iterator& other) const {
    return !(*this == other);
}

Station::ConstIterator::ConstIterator(const Station* station, std::size_t index)
    : station_(station), index_(index) {
}

Station::ConstIterator::reference Station::ConstIterator::operator*() const {
    return *station_->modules_[index_];
}

Station::ConstIterator::pointer Station::ConstIterator::operator->() const {
    return station_->modules_[index_].get();
}

Station::ConstIterator& Station::ConstIterator::operator++() {
    ++index_;
    return *this;
}

Station::ConstIterator Station::ConstIterator::operator++(int) {
    ConstIterator tmp = *this;
    ++(*this);
    return tmp;
}

bool Station::ConstIterator::operator==(const ConstIterator& other) const {
    return station_ == other.station_ and index_ == other.index_;
}

bool Station::ConstIterator::operator!=(const ConstIterator& other) const {
    return !(*this == other);
}

Station::Iterator Station::begin() {
    return Iterator(this, 0);
}

Station::Iterator Station::end() {
    return Iterator(this, modules_.size());
}

Station::ConstIterator Station::begin() const {
    return ConstIterator(this, 0);
}

Station::ConstIterator Station::end() const {
    return ConstIterator(this, modules_.size());
}