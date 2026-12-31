# Race Event System

The first native gameplay system for Horizon Roads is a lightweight checkpoint race flow.

## Included C++ actors

- HRRaceEventManager owns race state, expected checkpoint order, elapsed time and finish feedback.
- HRRaceCheckpoint is a configurable overlap volume that reports its index to the assigned race manager when a pawn enters.

## Unreal Editor setup

1. Build the C++ project in Unreal Engine 5.6.
2. Place one HRRaceEventManager in a test level and set Total Checkpoints.
3. Place the required HRRaceCheckpoint actors along the route.
4. Set each checkpoint's Race Manager reference to the manager in the level.
5. Set checkpoint indices in driving order, starting at 0.
6. Start the event by calling StartRace on the manager (for a temporary test, use a Level Blueprint key event).

The manager reports incorrect order, checkpoint progress and the final elapsed time using on-screen debug messages. The current player check accepts any APawn; production events should additionally validate the active player vehicle.

## Current limitations

This is a code-level gameplay foundation, not a finished race UI. It has not yet been compiled or exercised in Unreal Editor. It does not yet include countdown lights, AI opponents, route minimap, lap timing, medals, rewards, persistence or a polished HUD.
