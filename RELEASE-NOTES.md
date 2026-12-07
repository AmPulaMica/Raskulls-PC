# Raskulls PC v0.1.0 Beta

Initial beta release of the revived Windows x64 recompilation.

## Highlights

- Updated to ReXGlue 0.13.1 with Direct3D 12 rendering.
- Persistent game saves and PC settings.
- Fullscreen, adjustable display settings, VSync and frame-rate limits.
- Custom F4 settings menu and F6 UI performance overlay.
- Integrated first-run import from an original XBLA package or an extracted game folder.
- SHA-256 compatibility verification for the supported game executable.
- Portable installation and trimmed runtime dependencies.
- RecompLauncher manifest with Easy Setup preparation and settings definitions.

## Known limitations

- Beta: full campaign and all game modes have not been comprehensively tested.
- Higher frame rates are experimental; 60 FPS is recommended.
- F6 measures UI frame cadence rather than independently measured guest FPS.
- RecompLauncher preparation has passed manual testing; actual launcher UI, settings synchronization and save backups still need testing.
- Windows x64 / D3D12 only in this build.

## Installation

Extract the Windows ZIP into a writable folder and run `skull.exe`. Select your own legally obtained compatible game package or extracted files if prompted. Original game assets are not included.
