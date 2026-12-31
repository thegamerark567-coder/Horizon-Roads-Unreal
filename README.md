# Horizon Roads — Unreal Engine Edition

A new PC-first branch of the project, built as an Unreal Engine 5 C++ game foundation. The Three.js prototype remains in the separate `Open-World-Racer` repository; this repo is the native-game track.

## Target
- Unreal Engine 5.6 project (`HorizonRoads.uproject`)
- Windows PC first; controller-ready input mappings
- C++ gameplay foundation with physics-driven arcade vehicle pawn and chase camera
- Rendering defaults prepared for Lumen, Virtual Shadow Maps and Nanite-capable assets

## Current status
This is the **first playable foundation**, not a finished open-world game. It contains a compilable project structure and a basic physics-driven placeholder vehicle. Production-quality cars, roads, terrain, lighting, audio, missions, traffic and world streaming still need to be authored and tested in Unreal Editor.

## Open on a Windows PC
1. Install Unreal Engine 5.6 through Epic Games Launcher and install Visual Studio 2022 with the **Game development with C++** workload.
2. Download or clone this repository.
3. Right-click `HorizonRoads.uproject` and choose **Generate Visual Studio project files**.
4. Open `HorizonRoads.sln`, build the `Development Editor` target, then open `HorizonRoads.uproject`.
5. Create a level named `Main` with a large landscape/road test area, set it as the editor startup map, and press Play. The initial pawn is intentionally a physics test block until licensed vehicle art is added.

## Controls
- W / S: throttle / reverse
- A / D: steering
- Space: handbrake
- Gamepad left stick: steering; gamepad face button right: handbrake

## Important constraints
Unreal Editor and a Windows build environment are required to compile and run this native PC project. GitHub can store and version the source, but it cannot replace the Unreal Editor or verify rendering/physics. No third-party game assets are bundled yet; add only assets you own or are licensed to use.

## Planned production milestones
1. Replace the test chassis with a properly rigged vehicle and Chaos Vehicles setup.
2. Build a large streamed landscape with road spline tooling, biomes, foliage and weather.
3. Add checkpoint races, speed zones, point-to-point events and solo progression (no club system).
4. Add traffic, traffic rules, world activities, audio and save progression.
5. Profile and optimise for a range of PC GPUs, then package a Windows build.
