# Graphics hook research — CUSA00419 1.57

Date: 2026-12-11

## Purpose

Record a source-backed route for investigating an in-game overlay without inventing GTA V addresses or treating a standalone PS4 graphics sample as a game overlay.

## Verified upstream evidence

1. The official GoldHEN Plugins SDK exposes a detour/hook implementation (Detour.h, Detour.c) and process metadata support (GoldHEN.h). The SDK describes itself as a PRX hook/patch SDK for Orbis OS.
2. The official GoldHEN Plugins Repository contains plugin_src/frame_logger/source/main.c. It declares and hooks sceGnmSubmitAndFlipCommandBuffers using HOOK_INIT, HOOK32, HOOK_CONTINUE, and UNHOOK. This is concrete evidence that a plugin can observe the game's graphics submission path.
3. The same official plugin repository contains plugin_src/game_call_example/source/main.c, which demonstrates reading the current process base address and calling a game function using a title-specific offset.
4. The OpenOrbis graphics sample demonstrates standalone framebuffer rendering through VideoOut. It is a homebrew application sample, not proof that the same rendering path can be inserted into an already-running GTA V frame.

Upstream references:
- https://github.com/GoldHEN/GoldHEN_Plugins_SDK
- https://github.com/GoldHEN/GoldHEN_Plugins_Repository/blob/main/plugin_src/frame_logger/source/main.c
- https://github.com/GoldHEN/GoldHEN_Plugins_Repository/blob/main/plugin_src/game_call_example/source/main.c
- https://github.com/OpenOrbis/OpenOrbis-PS4-Toolchain/tree/master/samples/graphics

## What this establishes

- A GNM submit/flip hook is a plausible integration point to investigate for frame-synchronous work.
- GoldHEN provides detour utilities and process metadata primitives.
- A game-call pattern exists in upstream examples, but its offsets are title/build-specific.

## What it does NOT establish

- It does not provide a safe drawing API for injecting a 2D overlay into GTA V.
- It does not supply a CUSA00419 1.57 hook address, native invoker, GTA script-thread integration, or vehicle spawn function.
- It does not prove the upstream example's offsets or assumptions apply to CUSA00419.
- It does not establish GoldHEN v2.4b18 compatibility with firmware 12.52. The published v2.4b18 support list ends at firmware 11.00; the user's reported setup therefore remains unverified.
- It does not supply Land Cruiser 300, Patrol, Hilux, or G63 game-ready model assets.

## Required gates before a real menu build

1. Verify the exact game identity and update by reading the running process metadata and matching the EBOOT build.
2. Identify and independently validate the CUSA00419 1.57 frame-hook target. Never reuse CUSA00411 offsets.
3. Prove the hook can be installed and removed cleanly, with no recursion, deadlock, or frame instability.
4. Establish a rendering path that preserves the game's command buffers and render state. A standalone VideoOut framebuffer loop is not sufficient.
5. Implement a minimal non-interactive overlay and test frame pacing and safe unload.
6. Only then add Arabic menu navigation and a verified GTA-side vehicle spawn path.
7. Add legally usable, correctly converted vehicle assets and validate streaming, cleanup, and memory use.
8. Package a PKG only after the PRX, assets, configuration, and install/uninstall paths are complete and tested.

## Current project status

The current project PRX still only monitors Triangle + Square and sends a system notification. It does not install the GNM hook, draw an overlay, call GTA functions, or spawn vehicles. No final PKG is available. Do not install the bootstrap PRX as the requested mod menu.

## Firmware caution

The official GoldHEN v2.4b18 release notes list support through firmware 11.00. Firmware 12.52 is not listed there. This is a compatibility warning, not proof that the user's environment cannot run; exact provenance and runtime behavior must be validated before claiming support.
