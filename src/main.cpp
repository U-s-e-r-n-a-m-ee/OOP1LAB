#include "Station.h"
#include "ModuleFactory.h"
#include <iostream>
#include <string>
#include <exception>

std::string stateToString(ModuleState state) {
    switch (state) {
    case ModuleState::Operational: return "Operational";
    case ModuleState::Repair: return "Repair";
    case ModuleState::Emergency: return "Emergency";
    }
    return "Unknown";
}

void printStation(const Station& station, const std::string& title) {
    std::cout << title << "\n";
    for (const auto& module : station) {
        std::cout << "  ID=" << module.getId()
            << " type=" << module.getType()
            << " name=" << module.getName()
            << " state=" << stateToString(module.getState())
            << " active=" << (module.isActive() ? "yes" : "no")
            << " durability=" << module.getDurability().getCurrent() << "/" << module.getDurability().getMax()
            << " consumption=" << module.getConsumption().getValue()
            << " capacity=" << module.getCapacity().getValue()
            << " efficiency=" << module.getEfficiency() << "%\n";
    }
    std::cout << "\n";
}

int main() {
    try {
        Station station(10);
        StandardModuleFactory standard;
        AdvancedModuleFactory advanced;

        station.addModule(standard.createCrewCabin());
        station.addModule(standard.createMedicalCabin());
        station.addModule(standard.createSolarModule());
        station.addModule(standard.createReactorModule());
        station.addModule(standard.createBiologyLab());
        station.addModule(standard.createPhysicsLab());
        station.addModule(advanced.createCrewCabin());
        station.addModule(advanced.createSolarModule());

        printStation(station, "Initial station");

        Station empty(3);
        for (const auto& module : empty) {
            (void)module;
        }
        std::cout << "Empty station iteration ok\n\n";

        auto firstIt = station.begin();
        auto secondIt = station.begin();
        ++firstIt;
        std::cout << "Independent iterators: first=" << firstIt->getId()
            << " second=" << secondIt->getId() << "\n\n";

        Station copy = station;
        Module& copyModule = copy.findById(copy.begin()->getId());
        copyModule.damage(30);
        copyModule.deactivate();
        copyModule.setState(ModuleState::Repair);

        printStation(station, "Original after copy modification");
        printStation(copy, "Copy after modification");

        int firstId = station.begin()->getId();
        station.moveModule(0, 2);
        station.removeById(firstId);
        station.removeByIndex(0);
        printStation(station, "After move and removals");

        Station small(2);
        small.addModule(standard.createCrewCabin());
        small.addModule(standard.createMedicalCabin());
        try {
            small.addModule(standard.createSolarModule());
        }
        catch (const std::exception& e) {
            std::cout << "Limit error: " << e.what() << "\n";
        }

        try {
            Durability bad(100, 150);
        }
        catch (const std::exception& e) {
            std::cout << "Durability error: " << e.what() << "\n";
        }

        try {
            EnergyConsumption bad(-1.0);
        }
        catch (const std::exception& e) {
            std::cout << "Consumption error: " << e.what() << "\n";
        }

        try {
            Capacity bad(-5);
        }
        catch (const std::exception& e) {
            std::cout << "Capacity error: " << e.what() << "\n";
        }

        try {
            station.removeById(9999);
        }
        catch (const std::exception& e) {
            std::cout << "Remove error: " << e.what() << "\n";
        }

        try {
            station.moveModule(0, 100);
        }
        catch (const std::exception& e) {
            std::cout << "Move error: " << e.what() << "\n";
        }

    }
    catch (const std::exception& e) {
        std::cerr << "Unhandled error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}