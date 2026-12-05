#pragma once
#include "Durability.h"
#include "EnergyConsumption.h"
#include "Capacity.h"
#include <string>
#include <memory>
#include <stdexcept>

enum class ModuleState { Operational, Repair, Emergency };

class Module {
public:
    Module(int id, std::string name, std::string category, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency);
    virtual ~Module() = default;

    Module(const Module&) = default;
    Module& operator=(const Module&) = default;
    Module(Module&&) = default;
    Module& operator=(Module&&) = default;

    int getId() const;
    const std::string& getName() const;
    const std::string& getCategory() const;

    Durability& getDurability();
    const Durability& getDurability() const;

    EnergyConsumption& getConsumption();
    const EnergyConsumption& getConsumption() const;

    Capacity& getCapacity();
    const Capacity& getCapacity() const;

    double getEfficiency() const;
    void setEfficiency(double value);

    ModuleState getState() const;
    bool isActive() const;
    int getPosition() const;

    void activate();
    void deactivate();
    void setState(ModuleState state);
    void moveToIndex(int index);
    void damage(int amount);
    void repair(int amount);

    virtual std::unique_ptr<Module> clone() const = 0;
    virtual std::string getType() const = 0;

    static int generateId();

protected:
    int id_;
    std::string name_;
    std::string category_;
    Durability durability_;
    EnergyConsumption consumption_;
    Capacity capacity_;
    double efficiency_;
    ModuleState state_;
    bool active_;
    int position_;
    static int nextId_;
};