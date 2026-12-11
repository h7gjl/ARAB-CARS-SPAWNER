# ARAB CARS SPAWNER
# Host core is separate from the device PRX. A successful host test is not a PS4 build.

CMAKE ?= cmake
BUILD_DIR ?= build/host
BUILD_TYPE ?= Release
PLUGIN_DIR := plugin_src/arab_cars_spawner

.PHONY: help validate-catalog host-configure host-build host-test check-ps4-env device-prx pkg clean

help:
	@echo "host-test      Build and run portable host tests"
	@echo "check-ps4-env  Validate OpenOrbis and GoldHEN SDK paths"
	@echo "device-prx     Build the GoldHEN PRX bootstrap"
	@echo "pkg            Blocked until a real PS4 installer and GP4 project exist"

host-configure:
	$(CMAKE) -S . -B "$(BUILD_DIR)" -DARAB_CARS_BUILD_TESTS=ON -DCMAKE_BUILD_TYPE="$(BUILD_TYPE)"

host-build: host-configure
	$(CMAKE) --build "$(BUILD_DIR)" --parallel

host-test: host-build
	ctest --test-dir "$(BUILD_DIR)" --output-on-failure

check-ps4-env:
	@test -n "$(OO_PS4_TOOLCHAIN)" || (echo "ERROR: set OO_PS4_TOOLCHAIN." >&2; exit 2)
	@test -f "$(OO_PS4_TOOLCHAIN)/link.x" || (echo "ERROR: OpenOrbis link.x missing." >&2; exit 2)
	@test -x "$(OO_PS4_TOOLCHAIN)/bin/linux/create-fself" || (echo "ERROR: create-fself missing or not executable." >&2; exit 2)
	@test -n "$(GOLDHEN_SDK)" || (echo "ERROR: set GOLDHEN_SDK." >&2; exit 2)
	@test -f "$(GOLDHEN_SDK)/Makefile" || (echo "ERROR: GoldHEN SDK Makefile missing." >&2; exit 2)
	@test -f "$(GOLDHEN_SDK)/crt/crtprx.c" || (echo "ERROR: GoldHEN SDK crtprx.c missing." >&2; exit 2)
	@command -v clang >/dev/null 2>&1 || (echo "ERROR: clang missing." >&2; exit 2)
	@command -v clang++ >/dev/null 2>&1 || (echo "ERROR: clang++ missing." >&2; exit 2)
	@test -f "$(OO_PS4_TOOLCHAIN)/lib/libc++.a" || (echo "ERROR: OpenOrbis libc++.a missing." >&2; exit 2)
	@test -f "$(OO_PS4_TOOLCHAIN)/lib/libc++abi.a" || (echo "ERROR: OpenOrbis libc++abi.a missing." >&2; exit 2)
	@test -f "$(OO_PS4_TOOLCHAIN)/lib/libunwind.a" || (echo "ERROR: OpenOrbis libunwind.a missing." >&2; exit 2)
	@command -v ld.lld >/dev/null 2>&1 || (echo "ERROR: ld.lld missing." >&2; exit 2)

device-prx: check-ps4-env
	$(MAKE) -C "$(GOLDHEN_SDK)" OO_PS4_TOOLCHAIN="$(OO_PS4_TOOLCHAIN)" PRINTF=1
	$(MAKE) -C "$(PLUGIN_DIR)" OO_PS4_TOOLCHAIN="$(OO_PS4_TOOLCHAIN)" GOLDHEN_SDK="$(GOLDHEN_SDK)"
	@test -s build/device/arab_cars_spawner.prx

pkg:
	@echo "BLOCKED: no PS4 installer application, PARAM.SFO, or validated GP4 packaging project exists."
	@echo "Refusing to create a placeholder PKG."
	@exit 2

clean:
	rm -rf "$(BUILD_DIR)" build/device "$(PLUGIN_DIR)/build"
