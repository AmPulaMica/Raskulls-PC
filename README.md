# Raskulls PC

**Version 0.1.1 Beta — Windows x64**

An unofficial native PC recompilation of Raskulls for Xbox 360, based on the original Raskulls recompilation project and ReXGlue 0.13.1. This release requires your own legally obtained game files. Original game assets are not included.

## Installation

1. Extract the release ZIP into a writable folder.
2. Open `skull.exe`.
3. If prompted, select your original Xbox 360 XBLA package or a folder containing `default.xex` and the extracted game assets. (For RecompLauncher only the 2nd option its live for compatibility)
4. The setup verifies the supported executable version and imports the game files into `assets/`. Start the game normally on subsequent launches.

Keep the runtime DLLs, `tools/`, `expected_xex.sha256` and configuration alongside the executable. Do not mix files from other releases.

## RecompLauncher

The included `recomplauncher.json` describes game inputs, preparation, launch, settings and saves. The preparation command accepts an extracted folder and exits after importing or verifying the game files:

```cmd
start /wait "" skull.exe "--prepare=C:\path\to\your\game"
```

Manual preparation and standalone launch have been tested. Full RecompLauncher integration, including settings and save backups, has not yet been verified in the launcher UI.

## Controls and settings

| Key | Action |
| --- | --- |
| F3 | SDK debug overlay |
| F4 | Custom PC settings |
| F6 | Performance overlay |
| F7 | Achievements |
| F8 | Advanced ReXGlue settings |

Use **Save settings** in the F4 menu to retain changes. Some display and rendering options require restarting. A controller is recommended.

## Requirements and limitations

- Windows x64 and a Direct3D 12-capable GPU with appropriate drivers. Exact minimum hardware requirements have not been established.
- Your own compatible Raskulls XBLA package or extracted game files. The executable hash verifies compatibility, not purchase ownership.
- The release defaults to 720p, VSync and 60 FPS. Higher frame limits are experimental and have not been extensively tested throughout the game.
- The F6 overlay reports UI frame cadence, not independently measured guest-game FPS.
- Full campaign completion and all game modes have not been comprehensively tested.
- Vulkan is not included in this release.

## Saves and updates

Saves and profile data are in `user/` beside the executable; PC settings are in `skull.toml`. Back up both before updating, and keep your own game files. Do not overwrite your configuration with a new default file if you want to retain personal settings.

## Troubleshooting

If setup rejects the game files, ensure that they match the supported executable version. An incomplete existing `assets/` directory is not automatically overwritten; back it up or move it aside before trying again. For bug reports, provide a description, hardware details, and relevant logs (`raskulls_013.log`, `setup-error.log` or `setup-extraction.log`, if present). Remove personal paths and information before sharing logs. Do not attach original game assets or packages.

See `CREDITS.md` and the included third-party notices for attribution. This is an unofficial fan project, not affiliated with or endorsed by the original game rights holders.

## Building from source

See [BUILD.md](BUILD.md) for SDK requirements, game-file preparation and the CMake build commands. Generated recompilation code is recreated locally from your own compatible game executable.
