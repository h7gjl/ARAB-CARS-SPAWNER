#pragma once

#include <iosfwd>
#include <string>

#include "vehicle_catalog.h"

namespace arab_cars {

// Loads the versioned JSON vehicle catalog. The output catalog is replaced
// only when the complete document is valid.
bool load_vehicle_catalog(std::istream& input, VehicleCatalog& output,
                          std::string& error);
}
