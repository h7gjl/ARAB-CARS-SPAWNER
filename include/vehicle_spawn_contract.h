#pragma once

#include "vehicle_catalog.h"

namespace arab_cars {

// This is a host-testable safety boundary, not a PS4 native invoker.
// A device adapter may be added only after its runtime/API is independently verified.
enum class SpawnGateResult {
    Ready,
    MissingBackend,
    RuntimeMismatch,
    MissingVehicleId,
    MissingModelAsset
};

class VehicleSpawnBackend {
public:
    virtual ~VehicleSpawnBackend() = default;
    virtual bool is_exact_target_runtime() const noexcept = 0;
    virtual bool request_spawn(const char* model_asset, const char* vehicle_id) noexcept = 0;
};

inline SpawnGateResult validate_spawn_request(
    const Vehicle& vehicle,
    const VehicleSpawnBackend* backend) noexcept {
    if (backend == nullptr) return SpawnGateResult::MissingBackend;
    if (!backend->is_exact_target_runtime()) return SpawnGateResult::RuntimeMismatch;
    if (vehicle.id.empty()) return SpawnGateResult::MissingVehicleId;
    if (vehicle.model_asset.empty()) return SpawnGateResult::MissingModelAsset;
    return SpawnGateResult::Ready;
}

inline SpawnGateResult request_vehicle_spawn(
    const Vehicle& vehicle,
    VehicleSpawnBackend* backend) noexcept {
    const auto gate = validate_spawn_request(vehicle, backend);
    if (gate != SpawnGateResult::Ready) return gate;
    return backend->request_spawn(vehicle.model_asset.c_str(), vehicle.id.c_str())
        ? SpawnGateResult::Ready
        : SpawnGateResult::RuntimeMismatch;
}

} // namespace arab_cars
