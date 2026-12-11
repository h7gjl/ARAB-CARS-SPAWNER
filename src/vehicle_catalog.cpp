#include "vehicle_catalog.h"

namespace arab_cars {
void VehicleCatalog::set_vehicles(const std::vector<Vehicle>& vehicles) {
    vehicles_ = vehicles;
}

const std::vector<Vehicle>& VehicleCatalog::vehicles() const {
    return vehicles_;
}

const Vehicle* VehicleCatalog::find_by_id(const std::string& id) const {
    for (const auto& vehicle : vehicles_) {
        if (vehicle.id == id) return &vehicle;
    }
    return nullptr;
}

std::vector<Vehicle> VehicleCatalog::by_category(const std::string& category) const {
    std::vector<Vehicle> matches;
    for (const auto& vehicle : vehicles_) {
        if (vehicle.category == category) matches.push_back(vehicle);
    }
    return matches;
}
}
