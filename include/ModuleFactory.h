#pragma once
#include "Module.h"
#include <memory>

class ModuleFactory {
public:
    virtual ~ModuleFactory() = default;

    virtual std::unique_ptr<Module> createCrewCabin() const = 0;
    virtual std::unique_ptr<Module> createMedicalCabin() const = 0;
    virtual std::unique_ptr<Module> createSolarModule() const = 0;
    virtual std::unique_ptr<Module> createReactorModule() const = 0;
    virtual std::unique_ptr<Module> createBiologyLab() const = 0;
    virtual std::unique_ptr<Module> createPhysicsLab() const = 0;
};

class StandardModuleFactory : public ModuleFactory {
public:
    std::unique_ptr<Module> createCrewCabin() const override;
    std::unique_ptr<Module> createMedicalCabin() const override;
    std::unique_ptr<Module> createSolarModule() const override;
    std::unique_ptr<Module> createReactorModule() const override;
    std::unique_ptr<Module> createBiologyLab() const override;
    std::unique_ptr<Module> createPhysicsLab() const override;
};

class AdvancedModuleFactory : public ModuleFactory {
public:
    std::unique_ptr<Module> createCrewCabin() const override;
    std::unique_ptr<Module> createMedicalCabin() const override;
    std::unique_ptr<Module> createSolarModule() const override;
    std::unique_ptr<Module> createReactorModule() const override;
    std::unique_ptr<Module> createBiologyLab() const override;
    std::unique_ptr<Module> createPhysicsLab() const override;
};