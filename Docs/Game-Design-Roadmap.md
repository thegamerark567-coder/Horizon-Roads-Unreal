# Horizon Roads — Game Design & Production Roadmap

## 1. Product identity

**Horizon Roads** is an original, PC-first open-world driving game. Its visual ambition is modern AAA open-world racing quality, with a bright, readable driving world, detailed vehicles, convincing road surfaces, strong lighting and satisfying vehicle feedback. It takes broad inspiration from the freedom and event variety of Forza Horizon and the street-racing atmosphere and driving focus of CarX Street, without copying their maps, brands, cars, UI or proprietary content.

**Design pillars**
- Driving first: responsive handling, readable roads and rewarding car control.
- A world worth exploring: varied biomes, scenic routes, shortcuts and landmarks.
- Player freedom: choose events and explore without forced club membership.
- Meaningful car progression: collect, upgrade and tune cars with clear feedback.
- High visual quality with scalable settings for different PC hardware.

## 2. World structure

The world should be a single connected region, partitioned for streaming and performance. Its final geography and scale will be determined by production and performance tests rather than guessed early.

### Planned districts
- **Downtown:** dense streets, intersections, tunnels, parking structures and night lighting.
- **Outer suburbs:** flowing arterial roads, roundabouts, residential streets and commercial strips.
- **Mountain region:** switchbacks, elevation changes, overlooks and technical roads.
- **Countryside:** open roads, fields, tree lines, small settlements and long sightlines.
- **Industrial port:** warehouses, container yards, wide roads and technical corners.
- **Coast and waterfront:** sea-facing roads, bridges, beaches and selected reflective water areas.
- **Highway network:** multi-lane routes, interchanges, tunnels and long-distance runs.
- **Off-road areas:** dirt tracks, gravel routes and rough terrain where suitable.

World features: landmarks, garages, fuel/repair-style service locations where gameplay needs them, discoverable event markers, traffic routes, roadside props, vegetation, ambient audio and weather/time-of-day variation.

## 3. Driving and vehicle systems

### Vehicle foundation
Move from the current placeholder rigid-body pawn to a properly rigged Chaos Vehicles implementation. Each vehicle needs:
- Correct wheel and suspension setup.
- Engine torque curve, drivetrain layout and gearbox behaviour.
- Tyre grip, braking, handbrake and steering response.
- ABS/traction/stability assists as configurable gameplay options.
- Mass, centre of mass, aerodynamics and damage/visual response where supported.
- Camera modes, controller vibration and clear engine/tyre/road audio.

### Player car progression
- Garage and owned-car collection.
- Performance upgrades with understandable effects.
- Tuning for gearing, suspension, alignment, differential and assists.
- Paint, wheels and visual customisation using original or licensed assets.
- Save/load for cars, currency, event results and unlocks.

## 4. Solo event and mission design

There is **no club system** and no required crew progression. Activities are available through the world map, event markers and discovery.

- **Circuit races:** multiple laps on closed routes.
- **Sprint races:** point-to-point routes through varied districts.
- **Street races:** solo career rival events on public-road-inspired closed gameplay routes.
- **Time trials:** beat target times and improve personal records.
- **Drift challenges:** score through marked sections and linked corners.
- **Speed traps and speed zones:** achieve target speeds while staying on route.
- **Checkpoint runs:** navigate a sequence of gates against a timer.
- **Rival challenges:** one-on-one progression events with named fictional rivals.
- **Exploration challenges:** discover landmarks and complete route objectives.
- **Delivery/route missions:** reach destinations under optional time or driving-style constraints.

Each event should define a start trigger, route/checkpoints, rules, difficulty, target medals/rewards, completion state and replay support. Results should feed solo progression and unlocks.

## 5. Graphics and rendering target

The high-end target is not a promise of current achieved fidelity. Each feature needs actual assets, materials, scene setup and performance validation.

- Procedural noise: world-aligned detail variation for terrain, rock, dirt and selected road layers.
- Normal mapping: asphalt, rock, tyre and prop surface detail.
- Roughness maps: distinguish dry/wet asphalt, paint, glass, rubber and metal.
- Ambient occlusion: contact and crevice grounding, balanced with Lumen.
- Soft directional shadows: movable sun and Virtual Shadow Maps.
- Subsurface scattering: selected foliage and thin organic surfaces where appropriate.
- Planar reflections: selectively for suitable flat water surfaces.
- Water caustics: animated lighting patterns in shallow water where feasible.
- Fresnel rim lighting: restrained use on paint, wet surfaces and foliage.
- Volumetric fog: atmospheric depth and weather mood.
- Emissive bloom: signs, checkpoints, brake lights and night lighting.
- ACES filmic tone mapping: consistent exposure and colour response.

Also planned: Nanite where suitable, Lumen GI/reflections, high-quality sky/atmosphere, temporal upscaling, detailed car paint/glass, road decals, foliage variation, weather transitions and day/night lighting.

## 6. Audio, UI and world life

- Engine, exhaust, tyre, wind, collision and surface-specific road audio.
- Music and ambience with appropriate licensing.
- Traffic vehicles with predictable lanes, intersections and safe event boundaries.
- Map, minimap, route guidance, event UI, race HUD and results screen.
- Garage, upgrade and tuning interfaces.
- Pause/settings, graphics presets, input remapping and accessibility options.

## 7. Production milestones

### M0 — Foundation (current)
Unreal project structure, C++ module, placeholder vehicle pawn, input baseline and rendering configuration. Not yet editor-compiled or visually validated.

### M1 — Driving vertical slice
A real Chaos vehicle, one test car, camera, basic handling tuning, a greybox road loop and a repeatable driving test. Validate keyboard and controller.

### M2 — Visual environment slice
One polished district/route with terrain, road mesh/materials, foliage, lighting, sky, weather pass and a detailed vehicle. Validate the requested rendering features in-engine and profile frame time.

### M3 — Event gameplay
Reusable event framework, checkpoints, timers, race rules, results, rewards and first set of solo event types.

### M4 — World expansion
Streaming, district routes, traffic, exploration markers, garages and world ambience.

### M5 — Career and car systems
Save/load, currency, unlocks, garage, upgrades, tuning and rival progression.

### M6 — Polish and PC release preparation
Audio, UI, accessibility, optimisation, hardware testing, bug fixing and Windows packaging.

## 8. Definition of done and honest status

A feature is not considered complete merely because it appears in this plan or a config file. It must be implemented, built in Unreal, tested in an appropriate level and documented with its limitations. Screenshots must come from the actual running Unreal project; concept images must never be presented as gameplay evidence.

**Current state:** foundation and graphics configuration only. The game is not yet a finished playable build. A Windows PC with Unreal Engine 5.6 is ultimately required for editor compilation, asset authoring, visual testing and packaging.
