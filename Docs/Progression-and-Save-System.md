# Progression and Save System

The native Game Instance Subsystem provides a persistent profile for the single-player game.

## Included
- Persistent credits, player level and experience.
- Starter vehicle ownership and selected vehicle ID.
- Unique completed-event IDs to prevent duplicate event rewards.
- Blueprint-callable APIs for loading/saving, rewards and car unlocks.
- Automatic profile load when the Game Instance initializes.

## Event integration
After an event is successfully completed, call `CompleteEvent(EventId, CreditReward, ExperienceReward)`. Use a stable unique ID per event. The subsystem rejects duplicate completions. Garage UI can query credits and ownership, then call `UnlockCar(CarId, Cost)`.

## Current limitations
This is the persistence and progression foundation, not a finished garage interface or balanced economy. Event actors and UI still need to call these APIs. Save slot is local to the current platform/user index. The project must be compiled and exercised in Unreal Editor before release.