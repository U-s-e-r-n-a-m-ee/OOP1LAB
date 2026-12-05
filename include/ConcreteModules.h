#pragma once
#include "Module.h"
#include <memory>
#include <string>
#include <utility>

class ResidentialModule : public Module {
protected:
    ResidentialModule(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : Module(id, std::move(name), "Residential", std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

public:
    ResidentialModule(const ResidentialModule&) = default;
    ResidentialModule& operator=(const ResidentialModule&) = default;
};

class CrewCabin : public ResidentialModule {
public:
    CrewCabin(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : ResidentialModule(id, std::move(name), std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

    CrewCabin(const CrewCabin&) = default;
    CrewCabin& operator=(const CrewCabin&) = default;

    std::unique_ptr<Module> clone() const override {
        return std::make_unique<CrewCabin>(*this);
    }

    std::string getType() const override { return "CrewCabin"; }
};

class MedicalCabin : public ResidentialModule {
public:
    MedicalCabin(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : ResidentialModule(id, std::move(name), std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

    MedicalCabin(const MedicalCabin&) = default;
    MedicalCabin& operator=(const MedicalCabin&) = default;

    std::unique_ptr<Module> clone() const override {
        return std::make_unique<MedicalCabin>(*this);
    }

    std::string getType() const override { return "MedicalCabin"; }
};

class EnergyModule : public Module {
protected:
    EnergyModule(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : Module(id, std::move(name), "Energy", std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

public:
    EnergyModule(const EnergyModule&) = default;
    EnergyModule& operator=(const EnergyModule&) = default;
};

class SolarModule : public EnergyModule {
public:
    SolarModule(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : EnergyModule(id, std::move(name), std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

    SolarModule(const SolarModule&) = default;
    SolarModule& operator=(const SolarModule&) = default;

    std::unique_ptr<Module> clone() const override {
        return std::make_unique<SolarModule>(*this);
    }

    std::string getType() const override { return "SolarModule"; }
};

class ReactorModule : public EnergyModule {
public:
    ReactorModule(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : EnergyModule(id, std::move(name), std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

    ReactorModule(const ReactorModule&) = default;
    ReactorModule& operator=(const ReactorModule&) = default;

    std::unique_ptr<Module> clone() const override {
        return std::make_unique<ReactorModule>(*this);
    }

    std::string getType() const override { return "ReactorModule"; }
};

class ResearchModule : public Module {
protected:
    ResearchModule(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : Module(id, std::move(name), "Research", std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

public:
    ResearchModule(const ResearchModule&) = default;
    ResearchModule& operator=(const ResearchModule&) = default;
};

class BiologyLab : public ResearchModule {
public:
    BiologyLab(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : ResearchModule(id, std::move(name), std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

    BiologyLab(const BiologyLab&) = default;
    BiologyLab& operator=(const BiologyLab&) = default;

    std::unique_ptr<Module> clone() const override {
        return std::make_unique<BiologyLab>(*this);
    }

    std::string getType() const override { return "BiologyLab"; }
};

class PhysicsLab : public ResearchModule {
public:
    PhysicsLab(int id, std::string name, Durability durability,
        EnergyConsumption consumption, Capacity capacity, double efficiency)
        : ResearchModule(id, std::move(name), std::move(durability),
            std::move(consumption), std::move(capacity), efficiency) {
    }

    PhysicsLab(const PhysicsLab&) = default;
    PhysicsLab& operator=(const PhysicsLab&) = default;

    std::unique_ptr<Module> clone() const override {
        return std::make_unique<PhysicsLab>(*this);
    }

    std::string getType() const override { return "PhysicsLab"; }
};