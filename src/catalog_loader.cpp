#include "catalog_loader.h"

#include <istream>
#include <string>
#include <unordered_set>
#include <vector>

#include "picojson.h"

namespace arab_cars {
namespace {

bool read_required_string(const picojson::value& object, const std::string& key,
                          std::string& output, std::string& error) {
    if (!object.contains(key) || !object.get(key).is<std::string>()) {
        error = "required string field is missing or has the wrong type: " + key;
        return false;
    }
    output = object.get(key).get<std::string>();
    if (output.empty()) {
        error = "required string field is empty: " + key;
        return false;
    }
    return true;
}

bool read_nullable_string(const picojson::value& object, const std::string& key,
                          std::string& output, std::string& error) {
    if (!object.contains(key) || object.get(key).is<picojson::null>()) {
        output.clear();
        return true;
    }
    if (!object.get(key).is<std::string>()) {
        error = "field must be a string or null: " + key;
        return false;
    }
    output = object.get(key).get<std::string>();
    return true;
}

}  // namespace

bool load_vehicle_catalog(std::istream& input, VehicleCatalog& output,
                          std::string& error) {
    error.clear();
    picojson::value root;
    const std::string parse_error = picojson::parse(root, input);
    if (!parse_error.empty()) {
        error = "invalid JSON: " + parse_error;
        return false;
    }
    input >> std::ws;
    if (input.peek() != std::char_traits<char>::eof()) {
        error = "unexpected data after the JSON document";
        return false;
    }
    if (!root.is<picojson::object>()) {
        error = "catalog root must be an object";
        return false;
    }

    const picojson::value& entries = root.get("vehicles");
    if (!entries.is<picojson::array>()) {
        error = "catalog field 'vehicles' must be an array";
        return false;
    }

    std::vector<Vehicle> parsed;
    std::unordered_set<std::string> ids;
    const picojson::array& array = entries.get<picojson::array>();
    parsed.reserve(array.size());

    for (std::size_t i = 0; i < array.size(); ++i) {
        const picojson::value& entry = array[i];
        if (!entry.is<picojson::object>()) {
            error = "vehicle entry " + std::to_string(i) + " must be an object";
            return false;
        }

        Vehicle vehicle{};
        if (!read_required_string(entry, "id", vehicle.id, error) ||
            !read_required_string(entry, "name_ar", vehicle.name_ar, error) ||
            !read_required_string(entry, "manufacturer", vehicle.manufacturer, error) ||
            !read_required_string(entry, "category", vehicle.category, error) ||
            !read_required_string(entry, "asset_status", vehicle.asset_status, error) ||
            !read_nullable_string(entry, "model_asset", vehicle.model_asset, error) ||
            !read_nullable_string(entry, "base_model", vehicle.base_model, error)) {
            error = "vehicle entry " + std::to_string(i) + ": " + error;
            return false;
        }

        if (!ids.insert(vehicle.id).second) {
            error = "duplicate vehicle id: " + vehicle.id;
            return false;
        }
        parsed.push_back(vehicle);
    }

    output.set_vehicles(parsed);
    return true;
}

}  // namespace arab_cars
