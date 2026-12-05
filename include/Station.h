#pragma once
#include "Module.h"
#include <vector>
#include <memory>
#include <cstddef>
#include <iterator>

class Station {
public:
    explicit Station(int maxModules);
    Station(const Station& other);
    Station& operator=(const Station& other);
    Station(Station&&) noexcept = default;
    Station& operator=(Station&&) noexcept = default;
    ~Station() = default;

    void addModule(std::unique_ptr<Module> module);
    void addModule(const Module& module);
    void removeById(int id);
    void removeByIndex(int index);
    Module& findById(int id);
    const Module& findById(int id) const;
    void moveModule(int fromIndex, int toIndex);
    int size() const;
    int getMaxModules() const;

    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = Module;
        using difference_type = std::ptrdiff_t;
        using pointer = Module*;
        using reference = Module&;

        Iterator(Station* station, std::size_t index);
        reference operator*() const;
        pointer operator->() const;
        Iterator& operator++();
        Iterator operator++(int);
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

    private:
        Station* station_;
        std::size_t index_;
    };

    class ConstIterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = const Module;
        using difference_type = std::ptrdiff_t;
        using pointer = const Module*;
        using reference = const Module&;

        ConstIterator(const Station* station, std::size_t index);
        reference operator*() const;
        pointer operator->() const;
        ConstIterator& operator++();
        ConstIterator operator++(int);
        bool operator==(const ConstIterator& other) const;
        bool operator!=(const ConstIterator& other) const;

    private:
        const Station* station_;
        std::size_t index_;
    };

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;

private:
    int maxModules_;
    std::vector<std::unique_ptr<Module>> modules_;

    void updatePositions();
    void checkIndex(int index) const;
};