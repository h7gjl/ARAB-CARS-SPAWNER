import copy
import json
import unittest
from pathlib import Path

from validate_vehicle_catalog import validate_catalog


class VehicleCatalogTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.catalog = json.loads(
            Path("config/vehicles.json").read_text(encoding="utf-8")
        )

    def test_repository_catalog_is_valid(self):
        self.assertEqual(validate_catalog(self.catalog), [])

    def test_duplicate_ids_are_rejected(self):
        data = copy.deepcopy(self.catalog)
        data["vehicles"].append(copy.deepcopy(data["vehicles"][0]))
        self.assertTrue(any("duplicate vehicle id" in e for e in validate_catalog(data)))

    def test_included_asset_requires_path(self):
        data = copy.deepcopy(self.catalog)
        data["vehicles"][0]["asset_status"] = "included"
        data["vehicles"][0]["model_asset"] = None
        self.assertTrue(any("says included" in e for e in validate_catalog(data)))

    def test_unincluded_asset_must_not_claim_path(self):
        data = copy.deepcopy(self.catalog)
        data["vehicles"][0]["asset_status"] = "not_included"
        data["vehicles"][0]["model_asset"] = "models/car.yft"
        self.assertTrue(any("asset is unavailable" in e for e in validate_catalog(data)))

    def test_required_custom_asset_is_valid_when_missing(self):
        data = copy.deepcopy(self.catalog)
        vehicle = data["vehicles"][0]
        vehicle["asset_status"] = "required_custom_ps4_asset"
        vehicle["model_asset"] = None
        self.assertEqual(validate_catalog(data), [])

    def test_unknown_vehicle_fields_are_rejected(self):
        data = copy.deepcopy(self.catalog)
        data["vehicles"][0]["game_spawn_name"] = "made_up"
        self.assertTrue(any("unknown keys" in e for e in validate_catalog(data)))

    def test_unsafe_vehicle_ids_are_rejected(self):
        data = copy.deepcopy(self.catalog)
        data["vehicles"][0]["id"] = 'car"><script>'
        self.assertTrue(any("lowercase letters" in e for e in validate_catalog(data)))

    def test_target_title_must_match_us_build(self):
        data = copy.deepcopy(self.catalog)
        data["vehicles"][0]["requirements"]["target_title"] = "CUSA00411"
        self.assertTrue(any("target_title must be CUSA00419" in e for e in validate_catalog(data)))

    def test_safety_policy_cannot_be_disabled(self):
        data = copy.deepcopy(self.catalog)
        data["policy"]["no_stock_vehicle_substitutes"] = False
        self.assertTrue(any("must be true" in e for e in validate_catalog(data)))


if __name__ == "__main__":
    unittest.main()
