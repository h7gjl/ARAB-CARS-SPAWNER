#include "vehicle_catalog.h"

namespace arab_cars {
void VehicleCatalog::set_vehicles(const std::vector<Vehicle>& vehicles) {
    vehicles_ = vehicles;
}
const std::vector<Vehicle>& VehicleCatalog::vehicles() const {
    return vehicles_;
}
}
