# Raskulls PC v0.1.3 Beta — Windows x64

## Highlights

- **Integrated standalone setup:** Launch `skull.exe` to configure the extracted base game, extracted Title Update 2 and optional Reinforcements 1 / 2 packages without RecompLauncher.
- **Reopen content setup:** Run `skull.exe --standalone-setup`.
- **RecompLauncher retained:** Easy Setup and launcher settings continue to work in local testing.
- **Build packaging improvement:** The source build now copies `expected_xex.sha256` alongside `skull.exe`.
- **TU2 and DLC support:** Carries forward v0.1.2 functionality and the achievement-enumeration compatibility workaround.

## Important: Keep your inputs separate

**Do not merge the game, TU2 and DLC files into one folder before installation.** Provide the setup with three separately prepared locations:

1. An **extracted base-game folder** with `default.xex` and game assets.
2. A **separately extracted Title Update 2 folder** with `default.xexp` and update resources.
3. A **DLC folder** containing the two **original, unextracted** Reinforcements 1 and 2 package files (optional; select each package individually).

The Grand Prix Pack is not supported by this installer. The release ZIP does **not** contain the original game's executable, game assets, updates, or DLC.

## Installation

**Standalone:** Extract the Windows ZIP into a writable directory and run `skull.exe`. Follow the initial content prompts. Subsequent launches use the prepared content. To reopen setup, use `skull.exe --standalone-setup`.

**RecompLauncher:** Use Easy Setup and select the extracted game folder, extracted TU2 folder and optional original DLC package files as separate inputs.

## Known limitations

- Beta: the full campaign and every mode have not been comprehensively tested.
- Higher frame-rate limits are experimental; 60 FPS is recommended.
- F6 shows UI frame cadence, not independently measured guest-game FPS.
- Windows x64 / Direct3D 12 only for this build.

---

# Earlier release history

## v0.1.2 Beta

- Added Title Update 2 support and optional Reinforcements 1 / 2 DLC installation.
- Added separate RecompLauncher Easy Setup inputs for game, TU2 and DLC packages.
- Added a targeted achievement-enumeration crash workaround while preserving observed achievement unlocking.

## v0.1.0 Beta

Initial beta release of the revived Windows x64 recompilation, including ReXGlue 0.13.1, Direct3D 12 rendering, saves, PC display settings, F4 settings, performance overlay, compatibility verification and a RecompLauncher manifest.
