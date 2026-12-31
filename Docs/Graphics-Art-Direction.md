# Horizon Roads — Forza-inspired PC graphics direction

This document turns the requested graphics keywords into the Unreal Engine 5 production plan. The target is a bright, detailed, believable open-world racing presentation: long scenic sightlines, grounded vehicles, rich road materials, convincing weather and lighting, and stable high frame rates. This is an art/engineering target, not a claim that the current repository already renders at Forza Horizon 5 quality.

## Rendering baseline

The project config enables the UE5 high-end PC path: Lumen global illumination and reflections, Virtual Shadow Maps, Nanite-capable geometry, TSR temporal upscaling, volumetric fog, ambient occlusion, bloom, and ACES-style filmic tonemapping. `DefaultScalability.ini` supplies an Epic-tier starting point. These settings are not a substitute for authored content, lighting, profiling, or platform testing. The final preset should be selected by measured GPU/CPU performance.

## Requested graphics keywords and implementation

1. **Procedural Noise** — Use tiled and world-aligned noise in landscape, rock, dirt, and road material layers. Blend macro variation (large colour/roughness changes) with fine grain so terrain does not look like a flat repeated texture. Use seeded noise and distance-based detail reduction to avoid visible repetition and excessive shader cost.
2. **Normal Mapping** — Author tangent-space normal maps for asphalt aggregate, cracks, rock strata, tyre wear and small surface details. Blend normals correctly in the master material; keep large terrain silhouettes in geometry/Nanite rather than faking them with normal maps.
3. **Roughness Map** — Drive roughness from packed material textures or masks: dry asphalt stays mostly rough, polished paint and glass are smoother, wet patches vary locally. Avoid making the entire road uniformly glossy.
4. **Ambient Occlusion** — Use Lumen's contact/indirect occlusion and carefully tuned screen-space AO for contact grounding under cars, rocks, foliage and barriers. Avoid excessive dark halos; validate at driving speed and at multiple resolutions.
5. **Soft Directional Shadows** — Use a movable directional sun, Virtual Shadow Maps, high-quality skylight contribution and tuned source angle. Use distance-field/contact-shadow support where beneficial. Validate foliage and vehicle shadow stability while moving.
6. **Subsurface Scattering** — Use Subsurface Profile shading selectively for thin leaves and other appropriate translucent organic surfaces. It is not a general effect for rocks, roads or car paint.
7. **Planar Reflection** — Reserve planar reflection captures for selected flat water surfaces where the view justifies the cost. Use Lumen/reflection captures for most other surfaces and reflection fallback on lower presets.
8. **Water Caustics** — Build a dedicated water material with animated projected caustic patterns, depth fade, absorption and restrained translucent highlights. Keep caustics local to shallow water and avoid expensive full-screen effects.
9. **Fresnel Rim Light** — Add a restrained view-angle Fresnel term to selected clearcoat/car-paint, wet surfaces and stylised foliage materials. It should support edge readability, not create a glowing outline around every object.
10. **Volumetric Fog** — Use Exponential Height Fog with Volumetric Fog enabled for sun shafts and atmospheric depth. Tune density by weather/time of day and use local fog volumes sparingly so distant scenery remains readable.
11. **Emissive Bloom** — Use emissive materials for festival signs, checkpoint gates, brake lights and night lighting, with bloom controlled by exposure and emissive intensity. Preserve highlight detail; avoid washing out the whole image.
12. **ACES Filmic Tone Mapping** — Keep a filmic ACES-style tonemapper and calibrate exposure, colour grading and highlights as one pipeline. Check bright skies, white paint, dark tunnels and night scenes to avoid clipped highlights or crushed shadows.

## Content needed for the intended look

- A properly modelled and textured hero car with correct proportions, wheels, glass, lights, interior, paint and LODs.
- A large authored landscape with layered terrain materials, road spline meshes, shoulders, barriers, drainage, decals and believable roadside dressing.
- A physically plausible sun/sky setup, HDR sky options, time-of-day lighting, weather presets and post-process volumes.
- Foliage and rock sets with Nanite/LOD strategy, wind animation and distance culling.
- Wet-road and water materials, reflection captures/planar captures, decals and emissive event props.
- Performance budgets for streaming, shader complexity, translucency, foliage, shadows and reflections.

## Validation checklist

- Compare the same scene at 1080p, 1440p and 4K with Epic and High presets.
- Profile GPU, CPU, memory, shader compilation and traversal stutter; do not infer performance from config values.
- Inspect car paint, glass, tyre contact, road roughness and shadow grounding in daylight, sunset, rain and night.
- Check temporal stability for foliage, thin geometry, reflections, fog and distant terrain while the car is moving.
- Capture real Unreal Editor screenshots and gameplay video only after the project builds and the scene is authored. No browser mock-up or generated concept image should be presented as an in-engine result.

## Current implementation status

The renderer configuration baseline is committed. The twelve visual techniques above are documented as material/scene implementation requirements; several require Unreal material assets and level content that are not yet in this source-only repository. The current placeholder vehicle is not a finished car model, and no Forza-level visual result has yet been built or verified.
