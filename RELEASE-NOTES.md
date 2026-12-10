# Raskulls PC v0.1.2 Beta

An update to the unofficial Windows x64 native recompilation, built with **ReXGlue 0.13.1**.

## Highlights

- **Title Update 2 support:** compatible extracted TU2 files and XEXP patch; the game reports patched version `0.0.3.3` in tested runs.
- **DLC support:** optional original Xbox 360 **Reinforcements 1** and **Reinforcements 2** packages, installed through the game's content manager.
- **RecompLauncher Easy Setup:** supports the extracted base-game folder, extracted TU2 folder, and both optional DLC packages. The Grand Prix Pack is excluded pending further compatibility testing.
- **Stability:** added a targeted workaround for a crash associated with achievement enumeration when both Reinforcements DLCs were installed.
- **Achievements:** an achievement unlock was observed to work with the compatibility workaround enabled.
- **Gameplay testing:** Story Mode and Multiplayer were tested with TU2 and both DLCs, including restart tests.

## Installation and updates

Use the updated `recomplauncher.json` and v0.1.2 executable/runtime files together. For RecompLauncher Easy Setup, the base game and TU2 must be provided as **extracted folders**; DLC 1 and DLC 2 must be provided as their **original package files**.

Back up existing game saves and `skull.toml` before updating. An Easy Setup conflict stating that a destination file already exists may require moving the previous copied DLC files aside before retrying setup. Preserve your originals.

**Original game files, updates and DLCs are not included.** Supply files from your own copy.

## Known limitations

- This is a beta. A full campaign playthrough and every game mode have not been verified.
- The achievement workaround targets the specific enumeration crash path; it is not a general guarantee that every achievement-related API behaves correctly.
- The separate Grand Prix Pack is not included in v0.1.2 Easy Setup while its behavior is unresolved.
- Windows x64 / Direct3D 12; experimental higher frame-rate settings are not fully validated.
- Fresh-machine packaging and source-rebuild verification should be completed before public release.

## Previous versions

- **v0.1.1 Beta:** earlier RecompLauncher and Windows build improvements.
- **v0.1.0 Beta:** initial revived Windows x64 recompilation powered by ReXGlue 0.13.1, with display settings, saves and the original game importer.
