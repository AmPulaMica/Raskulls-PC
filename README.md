# Raskulls PC

**Version 0.1.3 Beta — Windows x64**

An unofficial native PC recompilation of *Raskulls* (Xbox 360), built with ReXGlue 0.13.1. Version 0.1.3 adds an integrated standalone setup inside `skull.exe` while retaining RecompLauncher Easy Setup and the Title Update 2 / Reinforcements 1 and 2 support introduced in v0.1.2.

**Bring your own game files.** This project does not include the Xbox game executable, original game assets, title-update data, or DLC packages. Use files from a copy you own.

## Important: Keep your game, update and DLC files separate

**Do not combine the base-game files, Title Update 2 files, or DLC packages into the same folder before setup.** Prepare them as separate inputs, for example:

```text
Raskulls-Inputs/
├── Base-Game/
│   ├── default.xex
│   ├── Levels/
│   ├── Characters/
│   ├── Engine/
│   ├── SFX/
│   └── ... other original game folders
├── Title-Update-2/
│   ├── default.xexp
│   ├── StringTable/
│   ├── SFX/
│   └── ... other update files
└── DLC/
    ├── Reinforcements-1-original-package
    └── Reinforcements-2-original-package
```

- **Base game:** Select the **extracted game folder** containing `default.xex` and the game resources. Do not select the unextracted XBLA/STFS container.
- **Title Update 2:** Select the **separately extracted TU2 folder** containing `default.xexp` and its update resources.
- **Reinforcements 1 and 2:** Select each **original DLC package file** individually. **Do not extract these DLC packages** for setup. Keeping both package files in their own `DLC/` folder is fine.

The folder and file names in this example are illustrative. **Do not manually merge the TU2 files into `Base-Game/` or unpack the DLC packages into either extracted folder.** The setup handles installation and placement of supported content.

## Install without RecompLauncher (standalone)

1. Extract the **v0.1.3 Windows release ZIP** into a writable folder.
2. Launch `skull.exe`.
3. Follow the first-run prompts to choose your **extracted base-game folder** and **separately extracted Title Update 2 folder**.
4. If you have them, select the **original Reinforcements 1 and 2 DLC package files** when prompted. These are optional.
5. Finish setup and play. On later launches, `skull.exe` reuses the already prepared files without requiring the same first-run import.

To reopen standalone content setup, launch from Command Prompt in the game folder:

```cmd
skull.exe --standalone-setup
```

The standalone installer uses local copies of the game/update files as needed. Keep your original extracted inputs backed up separately; do not delete your only copy.

## Install with RecompLauncher

1. Install the **v0.1.3 Windows build** in RecompLauncher and start **Easy Setup**.
2. Select the **extracted base-game folder** containing `default.xex` and the original game resources.
3. Select the **separately extracted TU2 folder** containing `default.xexp` and the update resources.
4. Optionally select your **original Reinforcements 1 and 2 DLC package files**, one for each input; **do not extract** these packages.
5. Complete Easy Setup, then launch Raskulls from RecompLauncher.

RecompLauncher and standalone installation are both supported. If Easy Setup reports that a file already exists, back up or move aside conflicting files in the *installation*, then retry. Do not delete your only copy of any game or DLC files.

Only Reinforcements 1 and 2 are included in this setup. The separate Grand Prix Pack is not included while its compatibility remains unverified.

## Controls and settings

| Key | Action |
| --- | --- |
| F3 | SDK debug overlay |
| F4 | Custom PC settings |
| F6 | Performance overlay |
| F7 | Achievements |
| F8 | Advanced ReXGlue settings |

Use **Save settings** in the F4 menu to retain changes. Some display and rendering options require restarting. A controller is recommended.

## What's new in v0.1.3

- Added a first-run **standalone content setup directly inside `skull.exe`**; RecompLauncher is no longer required to configure game, TU2 and supported DLC files.
- Added `skull.exe --standalone-setup` to reopen content setup.
- Existing standalone installations can start normally without repeating initial import prompts.
- Preserved RecompLauncher Easy Setup, graphics/settings options and the Title Update 2 / Reinforcements 1 and 2 support from v0.1.2.
- Updated source builds to copy `expected_xex.sha256` next to `skull.exe` automatically.
- Verified standalone setup and RecompLauncher Easy Setup in local v0.1.3 testing.

### Previously added in v0.1.2

- Compatibility with Title Update 2 (patched game version `0.0.3.3` with the supported base executable).
- RecompLauncher inputs for extracted base-game files, extracted TU2 files and optional original Reinforcements 1 / 2 packages.
- Automatic installation support for the two Reinforcements DLCs.
- A targeted compatibility workaround for a crash during achievement enumeration with both DLCs; achievement unlocking was observed to work in testing, though every achievement path has not been exhaustively tested.

## Requirements and limitations

- Windows x64 with a Direct3D 12-capable GPU and suitable drivers. Minimum hardware requirements have not been established.
- Your own compatible extracted Xbox 360 base-game files and extracted Title Update 2 data. The executable hash checks compatibility, not purchase ownership.
- Reinforcements 1 and 2 are optional; Grand Prix Pack is excluded from this setup.
- The build defaults to 720p, VSync and 60 FPS. Higher limits are experimental. The F6 overlay reports UI cadence, not independently measured guest-game FPS.
- Full campaign completion and every game mode have not been comprehensively tested. This remains a beta release.
- Vulkan is not included in this Windows package.

## Saves, upgrades and troubleshooting

Save/profile data ordinarily resides under the configured user directory (commonly `user/` beside the executable), and PC settings are stored in `skull.toml`. Back them up before upgrading. Do not mix DLLs and executables from different builds.

If setup rejects a folder, check that you selected the correct **separate extracted folder** and that `default.xex` (base game) / `default.xexp` (TU2) is present where expected. **Do not merge the base game, TU2, and DLC inputs to try to fix a setup failure.** If files in an existing installation conflict with Easy Setup, back them up or move them aside rather than overwriting unknown content.

For crash reports, include reproduction steps, hardware and the relevant log from `logs/`. Remove personal paths before sharing; never upload original game files, DLCs, or your save data.

See [BUILD.md](BUILD.md) for source-build instructions, [RELEASE-NOTES.md](RELEASE-NOTES.md) for the changelog and [CREDITS.md](CREDITS.md) for attribution. This is an unofficial fan project, not affiliated with or endorsed by the rights holders.
