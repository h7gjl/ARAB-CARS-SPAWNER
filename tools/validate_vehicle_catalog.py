#!/usr/bin/env python3
"""Validate the vehicle catalog without claiming that model assets exist."""
import json
import re
import sys
from pathlib import Path

ALLOWED_TOP_LEVEL = {"catalog_version", "display_mode", "theme", "vehicles"}
ALLOWED_VEHICLE_KEYS = {
    "id", "name_ar", "manufacturer", "category", "model_asset", "asset_status"
}
ALLOWED_ASSET_STATUS = {"not_included", "included", "needs_review"}


def validate_catalog(data):
    errors = []
    if not isinstance(data, dict):
        return ["catalog root must be an object"]
    extra = set(data) - ALLOWED_TOP_LEVEL
    missing = ALLOWED_TOP_LEVEL - set(data)
    if extra:
        errors.append(f"unknown root keys: {sorted(extra)}")
    if missing:
        errors.append(f"missing root keys: {sorted(missing)}")
    if data.get("catalog_version") != 1:
        errors.append("catalog_version must be 1")
    if data.get("display_mode") not in {"compact", "comfortable"}:
        errors.append("display_mode must be compact or comfortable")
    if data.get("theme") not in {"cyber"}:
        errors.append("theme must be cyber")

    vehicles = data.get("vehicles")
    if not isinstance(vehicles, list) or not vehicles:
        errors.append("vehicles must be a non-empty array")
        return errors

    seen_ids = set()
    for index, vehicle in enumerate(vehicles):
        prefix = f"vehicles[{index}]"
        if not isinstance(vehicle, dict):
            errors.append(f"{prefix} must be an object")
            continue
        extra = set(vehicle) - ALLOWED_VEHICLE_KEYS
        missing = ALLOWED_VEHICLE_KEYS - set(vehicle)
        if extra:
            errors.append(f"{prefix} has unknown keys: {sorted(extra)}")
        if missing:
            errors.append(f"{prefix} is missing keys: {sorted(missing)}")
        for key in ("id", "name_ar", "manufacturer", "category"):
            if not isinstance(vehicle.get(key), str) or not vehicle[key].strip():
                errors.append(f"{prefix}.{key} must be a non-empty string")
        vehicle_id = vehicle.get("id")
        if isinstance(vehicle_id, str):
            if not re.fullmatch(r"[a-z0-9_]+", vehicle_id):
                errors.append(f"{prefix}.id must use lowercase letters, digits, and underscores only")
            if vehicle_id in seen_ids:
                errors.append(f"duplicate vehicle id: {vehicle_id}")
            seen_ids.add(vehicle_id)
        status = vehicle.get("asset_status")
        asset = vehicle.get("model_asset")
        if status not in ALLOWED_ASSET_STATUS:
            errors.append(f"{prefix}.asset_status is invalid")
        if status == "included" and (
            not isinstance(asset, str) or not asset.strip()
        ):
            errors.append(f"{prefix} says included but has no model_asset")
        if status == "not_included" and asset is not None:
            errors.append(f"{prefix} says not_included but model_asset is set")
    return errors


def main():
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path("config/vehicles.json")
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (OSError, json.JSONDecodeError) as exc:
        print(f"catalog error: {exc}", file=sys.stderr)
        return 2
    errors = validate_catalog(data)
    if errors:
        for error in errors:
            print(f"ERROR: {error}", file=sys.stderr)
        return 1
    print(f"Catalog valid: {len(data['vehicles'])} entries; asset claims checked.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
