# Raskulls PC

**Version 0.1.2 Beta — Windows x64**

An unofficial native PC recompilation of *Raskulls* (Xbox 360), built with ReXGlue 0.13.1. Version 0.1.2 adds support for **Title Update 2** and the **Raskulls Reinforcements 1 and 2** DLC packages.

**Bring your own game files.** The PC build does not include the Xbox game executable, original game assets, title-update data, or DLC packages. Use files from a copy you own.

## Install with RecompLauncher (recommended)
Before u start any of these please have your game files,tu2 update and dlc files in separate folders,don't combine them.
1. Install the v0.1.2 Windows build in RecompLauncher and start **Easy Setup**.
2. Select the **extracted base-game folder** containing `default.xex` and the game files. Do not select the unextracted XBLA/STFS package for the base-game input.
3. Select the **extracted Title Update 2 folder** containing `default.xexp` and the update resources.
4. Optionally select your original **Reinforcements 1** and **Reinforcements 2** DLC package files. These DLC files should **not** be extracted for Easy Setup.
5. Complete setup and launch the game.

Only the two Reinforcements packages are supported in this v0.1.2 setup. The separate **Grand Prix Pack** is not included in Easy Setup while its compatibility is being investigated.

**If Easy Setup says a file already exists:** Back up or move aside the conflicting files in the installation and retry. Do not delete your only copy of the game or DLC. This is most likely when rerunning setup in an already-prepared development installation.

## Standalone and development launch

Keep `skull.exe`, its required runtime DLLs, `expected_xex.sha256`, the accompanying configuration files, and the prepared game files together. For manual development launches, the Title Update 2 resources can be selected with:

```cmd
skull.exe --title.update_root="C:\path\to\extracted\TU2" --app.user_root="C:\path\to\raskulls-user-data"
```

The executable uses the game files and DLC content installed for that build/profile. This command does not itself import missing game or update files. For the standalone first-run importer, follow the prompt and choose compatible extracted game files.

## Controls and settings

| Key | Action |
| --- | --- |
| F3 | SDK debug overlay |
| F4 | Custom PC settings |
| F6 | Performance overlay |
| F7 | Achievements |
| F8 | Advanced ReXGlue settings |

Use **Save settings** in the F4 menu to retain changes. Some display and rendering options require restarting. A controller is recommended.

## What's new in v0.1.2

- Added compatibility with **Title Update 2** (patched game version `0.0.3.3` when applied to the supported base executable).
- Added RecompLauncher Easy Setup inputs for extracted base-game files, extracted TU2 resources, and optional original **Reinforcements 1 / 2** packages.
- Added automatic installation support for the two Reinforcements DLCs.
- Added a targeted compatibility workaround for a crash during achievement enumeration when both DLCs are present. Achievement unlocking was observed to work in testing, but not every achievement path has been exhaustively tested.
- Tested Story Mode, Multiplayer, game restarts, DLC content, and achievement unlocks in the development build.

## Requirements and limitations

- Windows x64 with a Direct3D 12-capable GPU and suitable drivers. Minimum hardware requirements have not been established.
- Your own compatible extracted Xbox 360 base-game files, plus extracted TU2 data for the TU2 build. The included executable hash checks compatibility, not ownership.
- Reinforcements 1 and 2 are optional; the Grand Prix Pack is excluded from this setup.
- The build defaults to 720p, VSync and 60 FPS. Higher limits are experimental. The F6 overlay reports UI cadence, not independently measured guest-game FPS.
- Full campaign completion and every game mode have **not** been comprehensively tested. This remains a beta release.
- Vulkan is not included in this Windows package.

## Saves, upgrades and troubleshooting

Save/profile data ordinarily resides under the configured user directory (commonly `user/` beside the executable), and PC settings are stored in `skull.toml`. Back them up before upgrading. Do not mix DLLs and executables from different builds.

If setup rejects a folder, check that the correct extracted folder was selected and that `default.xex` / `default.xexp` is present where expected. If a previously installed file conflicts with Easy Setup, move it aside rather than overwriting unknown content.

For crash reports, include the reproduction steps, hardware and the relevant log from `logs/`. Remove personal paths before sharing; never upload original game files, DLCs, or your save data.

See [BUILD.md](BUILD.md) for source-build instructions, [RELEASE-NOTES.md](RELEASE-NOTES.md) for the changelog and [CREDITS.md](CREDITS.md) for attribution. This is an unofficial fan project, not affiliated with or endorsed by the rights holders.
