#include "vehicle_spawn_contract.h"

#include <cassert>
#include <cstring>
#include <iostream>

namespace {
class FakeBackend final : public arab_cars::VehicleSpawnBackend {
public:
    bool compatible = true;
    bool accept = true;
    int calls = 0;
    char last_model[64]{};
    char last_id[64]{};

    bool is_exact_target_runtime() const noexcept override { return compatible; }
    bool request_spawn(const char* model, const char* id) noexcept override {
        ++calls;
        std::strncpy(last_model, model, sizeof(last_model) - 1);
        std::strncpy(last_id, id, sizeof(last_id) - 1);
        return accept;
    }
};
}

int main() {
    using namespace arab_cars;
    const Vehicle valid{
        "toyota_land_cruiser_300",
        "تويوتا لاندكروزر 300",
        "Toyota",
        "SUV",
        "validated_model_name"
    };

    assert(validate_spawn_request(valid, nullptr) == SpawnGateResult::MissingBackend);

    FakeBackend backend;
    backend.compatible = false;
    assert(validate_spawn_request(valid, &backend) == SpawnGateResult::RuntimeMismatch);
    assert(request_vehicle_spawn(valid, &backend) == SpawnGateResult::RuntimeMismatch);
    assert(backend.calls == 0); // Never call an unverified runtime.

    backend.compatible = true;
    Vehicle missing_id = valid;
    missing_id.id.clear();
    assert(validate_spawn_request(missing_id, &backend) == SpawnGateResult::MissingVehicleId);

    Vehicle missing_asset = valid;
    missing_asset.model_asset.clear();
    assert(validate_spawn_request(missing_asset, &backend) == SpawnGateResult::MissingModelAsset);
    assert(request_vehicle_spawn(missing_asset, &backend) == SpawnGateResult::MissingModelAsset);
    assert(backend.calls == 0); // Placeholder catalog assets cannot be spawned.

    assert(request_vehicle_spawn(valid, &backend) == SpawnGateResult::Ready);
    assert(backend.calls == 1);
    assert(std::strcmp(backend.last_model, "validated_model_name") == 0);
    assert(std::strcmp(backend.last_id, "toyota_land_cruiser_300") == 0);

    backend.accept = false;
    assert(request_vehicle_spawn(valid, &backend) == SpawnGateResult::RuntimeMismatch);
    assert(backend.calls == 2);

    std::cout << "Spawn contract tests passed.\n";
    return 0;
}
