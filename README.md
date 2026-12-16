# LumaLine

LumaLine is a native Minecraft Bedrock Android mod for LeviLauncher. Its goal is
to draw thin, subtle outlines that follow the geometry of all visible blocks.
It is a native mod, not a shader or resource pack.

> **Development status:** early foundation. The .mcmod package and Mod Menu
> settings are being prepared. The world-render hook and block-outline renderer
> are not implemented yet, so this is not a playable outline release.

## Target platform

- Minecraft Bedrock for Android
- LeviLauncher Android with Preloader SDK 0.2.2
- Android ABI: arm64-v8a
- C++20, Android NDK 28.2.13676358, CMake 3.22+, Ninja, PowerShell 7+

The default manifest currently targets Minecraft 1.26.*. Runtime compatibility
must be verified against each game build before a release is advertised.

## Planned behavior

- Outline all visible block geometry, not only the selected block.
- Keep lines thin and understated.
- Follow non-cubic block shapes where the renderer exposes their geometry.
- Avoid shader-style lighting effects, glow, godrays, and water reflections.
- Keep the render path lightweight.

## Mod Menu settings

LumaLine registers a module in LeviLauncher Mod Menu with:

- **Thickness:** 0.5–3.0
- **Brightness:** 0.25–2.0
- **Outline Color:** hexadecimal color picker

Settings are persisted in the mod's config file. They are currently UI/configuration
plumbing; the renderer has not yet been connected to these values.

## Build

GitHub Actions builds an Android .mcmod ZIP package containing the native
library, manifest, and configuration. The workflow installs only Android
platform-tools through the SDK setup action, then installs the pinned NDK.

For a local build with the Android SDK installed:

    ./scripts/package.ps1 -Abi arm64-v8a

Import the generated .mcmod into LeviLauncher to test native mod installation
and Mod Menu registration. This development foundation is not a production
outline release.

## Safety and compatibility

Native mods execute inside the Minecraft process. Test in an isolated game
instance and back up important worlds. A successful build does not prove that a
game-version-specific render hook is safe or compatible.
