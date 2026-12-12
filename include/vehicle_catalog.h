#pragma once
#include <string>
#include <vector>

namespace arab_cars {
struct Vehicle {
    std::string id;
    std::string name_ar;
    std::string manufacturer;
    std::string category;
    std::string model_asset;
    std::string base_model;
    std::string asset_status;
};

class VehicleCatalog {
public:
    void set_vehicles(const std::vector<Vehicle>& vehicles);
    const std::vector<Vehicle>& vehicles() const;
private:
    std::vector<Vehicle> vehicles_;
};
}
