# Traffic and World Time

## Spline traffic vehicles
Place a spline component in the level, shape it along a road lane, then place one or more `HRSplineTrafficVehicle` actors and assign the route. Configure cruise speed, lateral offset, start distance and loop behavior. These actors provide deterministic ambient traffic motion along authored routes.

## World time actor
Place `HRWorldTimeWeather` in the level to create a movable directional sun, movable sky light and volumetric height fog. Set the starting hour and day length. Disable automatic time advancement to hold a fixed lighting setup. Blueprint can call `SetTimeOfDay` for scripted transitions.

## Limitations
Traffic currently follows spline speed without obstacle avoidance, traffic lights, lane changing or collision-aware braking. The time actor is a lighting/time foundation, not a complete weather simulation; rain, wet-road material response, clouds and weather transitions remain to be built. Sky atmosphere/cloud components and a full level lighting pass still need editor setup. Compile and validate in Unreal Engine before release.