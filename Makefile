# ARAB CARS SPAWNER
# Host validation is implemented. A PS4 PRX and PKG are NOT implemented yet.
# Keep host tests separate from device packaging so a green host build cannot
# be mistaken for a working PS4 plugin.

CMAKE ?= cmake
BUILD_DIR ?= build/host
BUILD_TYPE ?= Release

.PHONY: help host-configure host-build host-test check-ps4-env device-prx pkg clean

help:
	@echo "Targets:"
	@echo "  host-test      Configure, build and run portable host tests"
	@echo "  check-ps4-env  Check OpenOrbis and GoldHEN SDK prerequisites"
	@echo "  device-prx     Deliberately blocked until a real device plugin exists"
	@echo "  pkg            Deliberately blocked until a real PRX and GP4 project exist"
	@echo "  clean          Remove host build output"

host-configure:
	$(CMAKE) -S . -B "$(BUILD_DIR)" -DARAB_CARS_BUILD_TESTS=ON -DCMAKE_BUILD_TYPE="$(BUILD_TYPE)"

host-build: host-configure
	$(CMAKE) --build "$(BUILD_DIR)" --parallel

host-test: host-build
	ctest --test-dir "$(BUILD_DIR)" --output-on-failure

check-ps4-env:
	@test -n "$(OO_PS4_TOOLCHAIN)" || (echo "ERROR: set OO_PS4_TOOLCHAIN to the OpenOrbis toolchain root." >&2; exit 2)
	@test -d "$(OO_PS4_TOOLCHAIN)/include" || (echo "ERROR: OpenOrbis include directory not found: $(OO_PS4_TOOLCHAIN)/include" >&2; exit 2)
	@test -f "$(OO_PS4_TOOLCHAIN)/link.x" || (echo "ERROR: OpenOrbis link.x not found." >&2; exit 2)
	@test -x "$(OO_PS4_TOOLCHAIN)/bin/linux/create-fself" || (echo "ERROR: Linux create-fself not found or not executable." >&2; exit 2)
	@test -n "$(GOLDHEN_SDK)" || (echo "ERROR: set GOLDHEN_SDK to the GoldHEN_Plugins_SDK root." >&2; exit 2)
	@test -f "$(GOLDHEN_SDK)/Makefile" || (echo "ERROR: GoldHEN SDK Makefile not found." >&2; exit 2)
	@test -f "$(GOLDHEN_SDK)/crt/crtprx.c" || (echo "ERROR: GoldHEN SDK CRT source not found." >&2; exit 2)
	@command -v clang >/dev/null 2>&1 || (echo "ERROR: clang is required." >&2; exit 2)
	@command -v clang++ >/dev/null 2>&1 || (echo "ERROR: clang++ is required." >&2; exit 2)
	@command -v ld.lld >/dev/null 2>&1 || (echo "ERROR: ld.lld is required." >&2; exit 2)
	@echo "Toolchain paths look present. This does NOT mean this project has a buildable device plugin."

device-prx: check-ps4-env
	@if [ ! -f device/plugin/Makefile ] || [ ! -f device/plugin/source/main.c ]; then \
		echo "BLOCKED: no device/plugin/Makefile or device/plugin/source/main.c exists."; \
		echo "The repository currently contains only a portable host scaffold."; \
		exit 2; \
	fi
	$(MAKE) -C "$(GOLDHEN_SDK)" OO_PS4_TOOLCHAIN="$(OO_PS4_TOOLCHAIN)"
	$(MAKE) -C device/plugin OO_PS4_TOOLCHAIN="$(OO_PS4_TOOLCHAIN)" GOLDHEN_SDK="$(GOLDHEN_SDK)"

pkg:
	@if [ ! -f build/device/arab_cars_spawner.prx ]; then \
		echo "BLOCKED: a verified device PRX is missing; refusing to create a placeholder PKG."; \
		exit 2; \
	fi
	@if [ ! -f packaging/arab_cars_spawner.gp4 ]; then \
		echo "BLOCKED: no verified GP4 package project, param.sfo, or installer payload exists."; \
		exit 2; \
	fi
	@echo "BLOCKED: package creation command is intentionally not guessed. Add it only after validating the installed OpenOrbis packaging tools."

clean:
	rm -rf "$(BUILD_DIR)"
