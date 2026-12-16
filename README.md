# Raskulls PC V0.1.5

An unofficial Windows x64 port of the Xbox 360 version of **Raskulls**, built with [ReXGlue](https://github.com/rexglue/rexglue-sdk) and Direct3D 12.

[Download the latest release](https://github.com/AmPulaMica/Raskulls-PC/releases/latest) · [Installation](#installation) · [Settings](#settings) · [Report an issue](https://github.com/AmPulaMica/Raskulls-PC/issues/new)

## What you need

- A Windows x64 PC with a Direct3D 12–capable GPU.
- Your own copy of Raskulls for Xbox 360 and **Title Update 2 (TU2)**.
- Optional DLC packages for **Reinforcements 1** and **Reinforcements 2**.

The release contains the PC executable and runtime. Supply the game, update and any DLC separately.

## Installation

### Standalone

1. Open [Releases](https://github.com/AmPulaMica/Raskulls-PC/releases) and download the Windows x64 ZIP under **Assets**. For v0.1.5, choose `Raskulls-PC-v0.1.5-win-x64.zip`. GitHub’s automatic source archives are for developers.
2. Extract the entire ZIP into a new folder. Keep `skull.exe` and the DLLs together.
3. Run **`skull.exe`** and follow the first-run setup prompts. Select your base game, TU2 and any supported DLC you want to install.
4. Launch `skull.exe` again whenever you want to play.

To reopen setup, open Command Prompt in the game folder and run `skull.exe --standalone-setup`.

### RecompLauncher

Open [RecompLauncher](https://github.com/elripalda/RecompLauncher), select **Raskulls PC**, and follow **Easy Setup**. Provide your own game files when prompted.

### Updating

Back up your saves and `skull.toml` first. For a manual upgrade, extract the complete new release into a fresh folder. Keep the matching executable and DLLs together, especially `rexgpu-xenos-d3d12.dll`, which provides the color controls.

## Settings

| Key | Action |
| --- | --- |
| **F4** | Open display, graphics, audio and controller settings |
| **F6** | Toggle the frame-rate and frame-time overlay |
| **F8** | Open advanced ReXGlue settings |

### Picture too bright?

Open **F4 → Graphics → Output color**. Try **Gamma 1.10** in a familiar scene. Higher values darken midtones. If you already use a ReShade tone-mapping preset, disable it while comparing.

| Control | Default | Effect |
| --- | ---: | --- |
| Gamma | 1.00 | Adjusts midtones |
| Brightness | 0.00 | Raises or lowers the overall picture level |
| Contrast | 1.00 | Changes the separation between dark and light tones |
| Saturation | 1.00 | Changes color intensity. Set to 0 for grayscale. |

Changes appear while you play. Releasing a color slider saves all pending settings, including edits in other tabs. **Reset color settings** restores the original presentation. The F4 menu and F6 overlay keep their own colors.

## Troubleshooting

- **Missing DLL or missing color controls** — Extract the complete Windows ZIP again into a fresh folder. Check that the release's D3D12 DLL is next to `skull.exe`.
- **Setup rejects the game files** — Check that you're using the base game with the matching TU2. The supported build uses title ID `58410920`, media ID `1C2499EA`, and updated executable version `0.0.3.3`.
- **Unexpected brightness or high CPU usage** — Include your GPU, CPU, display mode, frame cap, VSync and HDR settings in your report. For color issues, attach screenshots of the same scene at default settings and with your adjustment.

[Open an issue](https://github.com/AmPulaMica/Raskulls-PC/issues/new) with your release version, steps to reproduce and the relevant log excerpt. Keep game files, DLC and personal information out of public reports.

## Building and credits

v0.1.5 uses **ReXGlue 0.15.0** with a custom D3D12 presentation shader. The Windows release includes `SDK/BUILD.md` and `SDK/rexglue-color.patch` for developers rebuilding the renderer.

See [CREDITS.md](CREDITS.md) for project acknowledgments. The release includes the ReXGlue license and third-party notices. This is an independent fan project.
