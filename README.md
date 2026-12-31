# Horizon Roads — Unreal Engine Edition

A PC-first open-world driving game built in Unreal Engine 5.6 with an original world, original identity and a high-end visual target inspired by the presentation quality of modern open-world racers.

The older Three.js experiment remains separate in `Open-World-Racer`. This repository is the native Unreal game.

## Game direction

- **Platform:** Windows PC first; controller and keyboard support.
- **Genre:** Open-world arcade/simcade street racing.
- **World:** A large, connected driving region with a dense city, mountain roads, countryside, industrial areas, highways and coastal/waterfront routes.
- **Progression:** Solo career built around discoverable events, rival challenges, time trials, point-to-point races, speed zones, drift challenges and exploration.
- **No club system:** No mandatory clubs, crew membership or club reputation progression.
- **Visual target:** Forza-Horizon-inspired fidelity, with original assets and art direction. This is a target, not a claim that the current build already reaches it.

## Current status

The repository currently contains the Unreal C++ project foundation, a basic physics-driven placeholder vehicle pawn, input/configuration foundations and a high-end rendering configuration baseline. It is **not yet a finished or verified playable open-world game**.

Production car assets, Chaos vehicle tuning, the authored world, road/terrain materials, mission systems, traffic, audio, UI, save progression and PC performance validation remain to be built and tested in Unreal Editor.

## Core gameplay plan

1. Replace the placeholder chassis with a properly rigged vehicle and Chaos Vehicles setup, including suspension, tyre grip, drivetrain, gearbox, braking, assists and tuning.
2. Build the streamed open world: city districts, highways, mountain passes, rural roads, industrial zones, coastlines, landmarks and off-road routes.
3. Add solo activities: circuit and sprint races, point-to-point street races, time trials, drift events, speed traps/zones, checkpoint challenges, delivery/route challenges and rival encounters.
4. Add progression: credits, event unlocks, car collection, upgrades, tuning, garage, player stats and save/load.
5. Add traffic, world ambience, dynamic weather/time-of-day, audio, map/navigation, event UI and accessibility/settings.
6. Profile and optimise across PC hardware tiers, then package and test a Windows build.

## Graphics direction

See [Docs/Graphics-Art-Direction.md](Docs/Graphics-Art-Direction.md) for the requested rendering techniques and implementation notes. See [Docs/Game-Design-Roadmap.md](Docs/Game-Design-Roadmap.md) for the full game direction and production milestones.

## Open in Unreal Engine

1. Install Unreal Engine 5.6 and Visual Studio 2022 with the **Game development with C++** workload.
2. Clone this repository.
3. Right-click `HorizonRoads.uproject` and generate Visual Studio project files.
4. Build the Development Editor target and open the project in Unreal Editor.
5. Create and author the initial test level and assets in the editor.

## Controls (current prototype)

- W / S: throttle / reverse
- A / D: steering
- Space: handbrake
- Gamepad left stick: steering; right face button: handbrake

## Important constraints

A Windows build environment and Unreal Editor are required to compile, run and validate this native project. GitHub stores the source but does not replace Unreal Editor or prove that rendering/physics work. No third-party game assets are bundled; use original or properly licensed assets only.
