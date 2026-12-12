#include "catalog_loader.h"
#include "check.h"

#include <iostream>
#include <sstream>
#include <string>

int main() {
    using namespace arab_cars;
    const std::string valid = R"json({
      "catalog_version": 1,
      "vehicles": [{
        "id": "toyota_land_cruiser_300",
        "name_ar": "تويوتا لاندكروزر 300",
        "manufacturer": "Toyota",
        "category": "SUV",
        "model_asset": null,
        "base_model": null,
        "asset_status": "stand_in"
      }]
    })json";

    VehicleCatalog catalog;
    std::string error;
    std::istringstream good(valid);
    CHECK(load_vehicle_catalog(good, catalog, error));
    CHECK(error.empty());
    CHECK(catalog.vehicles().size() == 1);
    CHECK(catalog.vehicles()[0].id == "toyota_land_cruiser_300");
    CHECK(catalog.vehicles()[0].model_asset.empty());
    CHECK(catalog.vehicles()[0].base_model.empty());
    CHECK(catalog.vehicles()[0].asset_status == "stand_in");

    const std::string duplicate = R"json({
      "vehicles": [
        {"id":"same","name_ar":"A","manufacturer":"X","category":"SUV","model_asset":null,"base_model":null,"asset_status":"stand_in"},
        {"id":"same","name_ar":"B","manufacturer":"X","category":"SUV","model_asset":null,"base_model":null,"asset_status":"stand_in"}
      ]
    })json";
    std::istringstream dup(duplicate);
    CHECK(!load_vehicle_catalog(dup, catalog, error));
    CHECK(error.find("duplicate vehicle id") != std::string::npos);
    CHECK(catalog.vehicles().size() == 1); // failed load does not partially replace it

    std::istringstream malformed("{");
    CHECK(!load_vehicle_catalog(malformed, catalog, error));
    CHECK(!error.empty());

    std::istringstream wrong_type(R"json({"vehicles":[{"id":7}]})json");
    CHECK(!load_vehicle_catalog(wrong_type, catalog, error));

    std::istringstream trailing(R"json({"vehicles":[]} garbage)json");
    CHECK(!load_vehicle_catalog(trailing, catalog, error));

    std::cout << "Catalog loader tests passed.\n";
}
