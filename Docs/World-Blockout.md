# Procedural World Blockout

AHRWorldBlockout is the first code-generated environment actor for Horizon Roads.

## What it creates

- A large starter ground slab.
- A closed eight-segment road loop with simple centre-line dashes.
- A configurable cluster of placeholder city buildings.
- Configurable roadside tree proxies.
- A deterministic random seed so the blockout is repeatable.

## How to use it

1. Open the project in Unreal Engine 5.6 after compiling the C++ project.
2. Drag `HRWorldBlockout` into an empty test level.
3. Adjust Building Count, Tree Count and Random Seed in the Details panel.
4. Place the vehicle pawn near the road and set the level's GameMode to `HRGameMode`.

The actor rebuilds its generated components when its properties change in the editor.

## Important status

This is a greybox environment for scale and route prototyping. The road and buildings are primitive-mesh placeholders, not final art. There are no landscape materials, terrain heightmaps, foliage assets, road shoulders, junctions, traffic, collision-tested vehicle routes, streaming cells or final lighting yet. It has not been compiled or visually tested in Unreal Editor.
