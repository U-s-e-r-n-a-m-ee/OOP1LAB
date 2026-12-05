#include "ModuleFactory.h"
#include "ConcreteModules.h"

std::unique_ptr<Module> StandardModuleFactory::createCrewCabin() const {
    return std::make_unique<CrewCabin>(
        Module::generateId(), "Standard Crew Cabin",
        Durability(100), EnergyConsumption(4.5), Capacity(10), 80.0);
}

std::unique_ptr<Module> StandardModuleFactory::createMedicalCabin() const {
    return std::make_unique<MedicalCabin>(
        Module::generateId(), "Standard Medical Cabin",
        Durability(90), EnergyConsumption(6.0), Capacity(6), 85.0);
}

std::unique_ptr<Module> StandardModuleFactory::createSolarModule() const {
    return std::make_unique<SolarModule>(
        Module::generateId(), "Standard Solar Module",
        Durability(80), EnergyConsumption(1.0), Capacity(0), 70.0);
}

std::unique_ptr<Module> StandardModuleFactory::createReactorModule() const {
    return std::make_unique<ReactorModule>(
        Module::generateId(), "Standard Reactor Module",
        Durability(120), EnergyConsumption(12.0), Capacity(0), 75.0);
}

std::unique_ptr<Module> StandardModuleFactory::createBiologyLab() const {
    return std::make_unique<BiologyLab>(
        Module::generateId(), "Standard Biology Lab",
        Durability(95), EnergyConsumption(8.0), Capacity(4), 90.0);
}

std::unique_ptr<Module> StandardModuleFactory::createPhysicsLab() const {
    return std::make_unique<PhysicsLab>(
        Module::generateId(), "Standard Physics Lab",
        Durability(100), EnergyConsumption(9.0), Capacity(3), 88.0);
}

std::unique_ptr<Module> AdvancedModuleFactory::createCrewCabin() const {
    return std::make_unique<CrewCabin>(
        Module::generateId(), "Advanced Crew Cabin",
        Durability(150), EnergyConsumption(3.5), Capacity(14), 95.0);
}

std::unique_ptr<Module> AdvancedModuleFactory::createMedicalCabin() const {
    return std::make_unique<MedicalCabin>(
        Module::generateId(), "Advanced Medical Cabin",
        Durability(140), EnergyConsumption(5.0), Capacity(9), 97.0);
}

std::unique_ptr<Module> AdvancedModuleFactory::createSolarModule() const {
    return std::make_unique<SolarModule>(
        Module::generateId(), "Advanced Solar Module",
        Durability(130), EnergyConsumption(0.7), Capacity(0), 92.0);
}

std::unique_ptr<Module> AdvancedModuleFactory::createReactorModule() const {
    return std::make_unique<ReactorModule>(
        Module::generateId(), "Advanced Reactor Module",
        Durability(180), EnergyConsumption(10.0), Capacity(0), 94.0);
}

std::unique_ptr<Module> AdvancedModuleFactory::createBiologyLab() const {
    return std::make_unique<BiologyLab>(
        Module::generateId(), "Advanced Biology Lab",
        Durability(145), EnergyConsumption(6.5), Capacity(6), 98.0);
}

std::unique_ptr<Module> AdvancedModuleFactory::createPhysicsLab() const {
    return std::make_unique<PhysicsLab>(
        Module::generateId(), "Advanced Physics Lab",
        Durability(150), EnergyConsumption(7.5), Capacity(5), 96.0);
}