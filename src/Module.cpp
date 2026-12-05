#include "Module.h"
#include <ciso646>
#include <stdexcept>
#include <utility>

int Module::nextId_ = 1;

Module::Module(int id, std::string name, std::string category, Durability durability,
    EnergyConsumption consumption, Capacity capacity, double efficiency)
    : id_(id),
    name_(std::move(name)),
    category_(std::move(category)),
    durability_(std::move(durability)),
    consumption_(std::move(consumption)),
    capacity_(std::move(capacity)),
    efficiency_(efficiency),
    state_(ModuleState::Operational),
    active_(false),
    position_(-1) {
    if (id_ <= 0) throw std::invalid_argument("Module id must be positive");
    if (efficiency_ < 0.0 or efficiency_ > 100.0) throw std::invalid_argument("Efficiency must be in range 0..100");
}

int Module::generateId() {
    return nextId_++;
}

int Module::getId() const { return id_; }
const std::string& Module::getName() const { return name_; }
const std::string& Module::getCategory() const { return category_; }

Durability& Module::getDurability() { return durability_; }
const Durability& Module::getDurability() const { return durability_; }

EnergyConsumption& Module::getConsumption() { return consumption_; }
const EnergyConsumption& Module::getConsumption() const { return consumption_; }

Capacity& Module::getCapacity() { return capacity_; }
const Capacity& Module::getCapacity() const { return capacity_; }

double Module::getEfficiency() const { return efficiency_; }

void Module::setEfficiency(double value) {
    if (value < 0.0 or value > 100.0) throw std::invalid_argument("Efficiency must be in range 0..100");
    efficiency_ = value;
}

ModuleState Module::getState() const { return state_; }
bool Module::isActive() const { return active_; }
int Module::getPosition() const { return position_; }

void Module::activate() {
    if (state_ != ModuleState::Operational) throw std::logic_error("Module is not operational");
    if (durability_.getCurrent() == 0) throw std::logic_error("Module has zero durability");
    active_ = true;
}

void Module::deactivate() {
    active_ = false;
}

void Module::setState(ModuleState state) {
    if (state == ModuleState::Operational and durability_.getCurrent() == 0) {
        throw std::logic_error("Cannot set operational state with zero durability");
    }
    state_ = state;
    if (state_ == ModuleState::Emergency) active_ = false;
}

void Module::moveToIndex(int index) {
    if (index < 0) throw std::invalid_argument("Index must be non-negative");
    position_ = index;
}

void Module::damage(int amount) {
    durability_.damage(amount);
    if (durability_.getCurrent() == 0) {
        state_ = ModuleState::Emergency;
        active_ = false;
    }
}

void Module::repair(int amount) {
    durability_.repair(amount);
    if (state_ == ModuleState::Emergency and durability_.getCurrent() > 0) {
        state_ = ModuleState::Repair;
    }
}