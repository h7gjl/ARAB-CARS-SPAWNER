# Script-thread rendering research — CUSA00419 1.57

Date: 2026-12-11

## Key finding

A graphics-submit hook is not, by itself, the right place to execute GTA V drawing natives or vehicle-spawn natives. A menu that uses the game's own UI natives must run in a valid GTA script/main-thread context. Calling those natives from the Pad worker or from an arbitrary GNM submission callback risks invalid thread context, re-entrancy, deadlocks, or a game crash.

## Public reference inspected

The public repository RaringM/ps5-gtav-menu documents and implements a PS4 plugin for GTA V Legacy CUSA00411 version 01.57. Its PS4 plugin documentation says it checks exact title/build before touching the game. Its PS4 game pipeline hooks PLAYER_PED_ID and runs the menu only on a valid player-ped return, on a new game frame, and outside a nested call. The menu then uses GTA native calls from that script-thread context.

References inspected:
- https://github.com/RaringM/ps5-gtav-menu/blob/main/docs/ps4-plugin.md
- https://github.com/RaringM/ps5-gtav-menu/blob/main/src/module/ps4/game.cpp
- https://github.com/RaringM/ps5-gtav-menu/blob/main/include/gtavmenu/frame_hook.h
- https://github.com/RaringM/ps5-gtav-menu/blob/main/LICENSE

## Compatibility boundary

The inspected plugin and generated native/address profiles target CUSA00411 01.57 (European title ID). The user's target is CUSA00419 01.57 (US title ID). These are not interchangeable. Do not transplant the CUSA00411 PLAYER_PED_ID hook address, native address table, prologue bytes, TLS offsets, script globals, or other generated target data into CUSA00419.

The repository is GPL-3.0. This project has not copied its implementation or target-specific data. It is being used only to understand the architecture and the exact compatibility boundary.

## Consequence for ARAB CARS SPAWNER

1. The current GNM submit hook is diagnostic only. It confirms that the plugin can be linked with the GNM driver and observe frame submission; it must not be treated as the GTA script-thread hook needed for drawing or spawning.
2. The correct next technical gate is to identify and verify a CUSA00419 01.57 game-thread callback/native handler, including its exact EBOOT identity and safe call context.
3. A script-thread bridge must accept queued requests from the controller worker and execute them on the verified game thread. The controller worker must never call GTA natives directly.
4. Once the game-thread bridge is verified, implement menu drawing with the game's native text/rectangle functions, then vehicle spawn with validated model hashes and streaming lifecycle.
5. Vehicle add-on models require separate PS4-compatible assets and licensing/redistribution checks. No such assets are currently included.

## Current verified artifact

Commit 0c9e8e6d5d825a1ae49fc58fc4adddd3ad317245 builds a 9,347-byte diagnostic PRX. GitHub Actions completed the PRX build and artifact upload successfully. This is CI build evidence only, not PS4 device validation, and it is not a menu or vehicle spawner.

Build run: https://github.com/h7gjl/ARAB-CARS-SPAWNER/actions/runs/48702335161

