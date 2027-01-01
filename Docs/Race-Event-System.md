# Race Event System

## Runtime pieces
- `AHRRaceEventManager` tracks active state, elapsed time and ordered checkpoint progress.
- `AHRaceStartTrigger` starts its assigned event when the player vehicle enters the trigger volume.
- `AHRRaceCheckpoint` registers only the player vehicle and relies on the manager to validate checkpoint order.
- `AHRGameHUD` displays speed, race progress and elapsed time.

## Editor setup
1. Place one Race Event Manager in the level and set its total checkpoint count.
2. Place one Race Start Trigger at the event start and assign that manager in its Race properties.
3. Place checkpoint actors along the route, assign the same manager and set indices from zero upward.
4. Ensure the player pawn is the project's vehicle pawn and its collision overlaps Pawn trigger volumes.

## Limitations
This is a single-player checkpoint event foundation. It does not yet provide a countdown, AI grid, lap system, route minimap, medal thresholds, event selection screen or full results UI. Compile and test in Unreal Editor before treating it as release-ready.