# LumaLine

LumaLine is a native Minecraft Bedrock Android mod for LeviLauncher. Its goal is
to draw thin, subtle outlines that follow the geometry of blocks throughout the
world. It is a native mod, not a shader or resource pack.

> **Development status:** early foundation. The package identity, native
> lifecycle, and configuration are being prepared. The world-render hook and
> block-outline renderer are not implemented yet, so this is not a playable
> outline release.

## Target platform

- Minecraft Bedrock for Android
- LeviLauncher Android with Preloader SDK 0.2.2
- Android ABI: `arm64-v8a`
- C++20, Android NDK 28.2.13676358, CMake 3.22+, Ninja, PowerShell 7+

The default manifest currently targets Minecraft `1.26.*`. Runtime compatibility
must be verified against each game build before a release is advertised.

## Planned behavior

- Outline all visible block geometry, not only the selected block.
- Keep lines thin and understated.
- Follow non-cubic block shapes where the renderer exposes their geometry.
- Avoid shader-style lighting effects, glow, godrays, and water reflections.
- Keep the render path lightweight and provide conservative settings.

## Build

The project uses GitHub Actions to build the Android package. The output is a
LeviLauncher `.levipack` containing the native library and configuration.

For a local build with the Android SDK installed:

```powershell
./scripts/package.ps1 -Abi arm64-v8a
```

Import the generated `.levipack` into LeviLauncher to test it. Do not use this
development foundation as a production release.

## Configuration

The initial configuration includes:

- `enabled`: master toggle
- `lineWidth`: intended outline thickness in pixels
- `opacity`: intended line opacity
- `drawThroughBlocks`: reserved option for visibility behavior

These settings are scaffolding only until the renderer is implemented.

## Safety and compatibility

Native mods execute inside the Minecraft process. Test in an isolated game
instance and back up important worlds. A successful build does not prove that a
game-version-specific render hook is safe or compatible.
