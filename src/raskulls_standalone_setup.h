#pragma once

// Portable first-run setup for Raskulls PC. This is separate from the
// RecompLauncher --prepare/--tu2 protocol, which remains unchanged.
#include "raskulls_setup.h"
#include <array>
#include <cstdint>
#include <fstream>
#include <stdexcept>

namespace raskulls_standalone {
namespace fs = std::filesystem;

inline constexpr char kDlc1[] = "3677BAA6D85608A7FADF57AE19DF8AFA58E91DD558";
inline constexpr char kDlc2[] = "7D4A18ADD1087EE736C94870BB964CB954AE512D58";

inline void validateUpdate(const fs::path& folder) {
    if (!fs::is_directory(folder) ||
        !fs::is_regular_file(folder / L"default.xexp") ||
        !fs::is_regular_file(folder / L"StringTable" / L"stringtable_header.str") ||
        !fs::is_regular_file(folder / L"SFX" / L"UpdateWaves.xwb")) {
        throw std::runtime_error(
            "Select the extracted Raskulls TU2 folder containing default.xexp, "
            "StringTable/stringtable_header.str, and SFX/UpdateWaves.xwb.");
    }
}

inline void ensurePatch(const fs::path& game, const fs::path& installedUpdate) {
    validateUpdate(installedUpdate);
    const fs::path from = installedUpdate / L"default.xexp";
    const fs::path to = game / L"default.xexp";
    if (fs::exists(to)) {
        if (!fs::is_regular_file(to) ||
            raskulls_setup::hashFile(to) != raskulls_setup::hashFile(from)) {
            throw std::runtime_error(
                "A different default.xexp is already beside the base game. "
                "Back up the current assets before installing a different TU2.");
        }
        return;
    }
    fs::copy_file(from, to);
}

inline void installUpdate(const fs::path& source, const fs::path& game) {
    using namespace raskulls_setup;
    validateUpdate(source);
    const fs::path dest = root / L"update";

    if (!fs::exists(dest)) {
        // Never stage inside a selected ancestor directory (recursive copy).
        const fs::path canonicalSource = fs::canonical(source);
        for (fs::path ancestor = fs::canonical(root);; ancestor = ancestor.parent_path()) {
            if (fs::equivalent(ancestor, canonicalSource))
                throw std::runtime_error("Choose a TU2 folder outside the game installation directory.");
            if (ancestor == ancestor.parent_path()) break;
        }
        const fs::path stagePath = root / (
            L".tu2-stage-" + std::to_wstring(GetCurrentProcessId()) +
            L"-" + std::to_wstring(GetTickCount64()));
        if (!fs::create_directory(stagePath))
            throw std::runtime_error("Cannot create a temporary TU2 directory.");
        Stage stage{stagePath};
        copyTree(source, stagePath);
        validateUpdate(stagePath);
        fs::rename(stagePath, dest);
        stage.path.clear();
    } else {
        validateUpdate(dest);
        if (hashFile(source / L"default.xexp") != hashFile(dest / L"default.xexp"))
            throw std::runtime_error(
                "A different TU2 is already installed. Existing game data was not overwritten.");
    }
    ensurePatch(game, dest);
}

// Check common STFS metadata before associating a user-selected package with
// a DLC slot. This does not replace ReXGlue's own package inspection on launch.
inline void validateDlcPackage(const fs::path& path) {
    std::ifstream f(path, std::ios::binary);
    std::array<unsigned char, 0x364> header{};
    if (!f.read(reinterpret_cast<char*>(header.data()),
                static_cast<std::streamsize>(header.size())))
        throw std::runtime_error("Selected DLC file is too small or cannot be read.");
    const std::string magic(reinterpret_cast<const char*>(header.data()), 4);
    if (magic != "LIVE" && magic != "PIRS" && magic != "CON ")
        throw std::runtime_error("Selected DLC is not an Xbox 360 STFS package.");
    auto be32 = [&](size_t i) -> std::uint32_t {
        return (std::uint32_t(header[i]) << 24) |
               (std::uint32_t(header[i + 1]) << 16) |
               (std::uint32_t(header[i + 2]) << 8) | header[i + 3];
    };
    if (be32(0x360) != 0x58410920)
        throw std::runtime_error("The selected DLC is not for Raskulls (Title ID mismatch).");
    if (be32(0x344) != 0x00000002)
        throw std::runtime_error("Select a Raskulls DLC package, not a title update or game package.");
}

inline void stageDlc(const fs::path& source, const char* canonicalName) {
    using namespace raskulls_setup;
    validateDlcPackage(source);
    const fs::path folder = root / L"raskulls_dlc";
    fs::create_directories(folder);
    const fs::path dest = folder / canonicalName;
    if (fs::exists(dest)) {
        if (!fs::is_regular_file(dest) || hashFile(source) != hashFile(dest))
            throw std::runtime_error(
                "This DLC slot already contains a different file. "
                "Move the existing DLC aside before changing it.");
        return;
    }
    const fs::path partial = folder / (std::string(canonicalName) + ".partial");
    if (fs::exists(partial))
        throw std::runtime_error("An incomplete DLC copy exists. Check the raskulls_dlc folder.");
    try {
        fs::copy_file(source, partial);
        validateDlcPackage(partial);
        fs::rename(partial, dest);
    } catch (...) {
        std::error_code ec;
        fs::remove(partial, ec);
        throw;
    }
}

inline void promptDlc(const wchar_t* name, const wchar_t* question,
                      const char* canonicalName) {
    using namespace raskulls_setup;
    if (fs::is_regular_file(root / L"raskulls_dlc" / canonicalName)) return;
    if (MessageBoxW(nullptr, question, L"Raskulls PC - Optional DLC",
                    MB_YESNO | MB_ICONQUESTION | MB_SETFOREGROUND) != IDYES)
        return;
    const fs::path source = pick(name, L"All files\0*.*\0\0");
    if (!source.empty()) stageDlc(source, canonicalName);
}

inline bool ensureStandaloneContent(fs::path& game,
                                    const std::string& expected,
                                    bool reconfigure,
                                    bool externalUpdateRoot) {
    using namespace raskulls_setup;
    bool firstTime = false;
    if (game.empty()) {
        const int action = MessageBoxW(nullptr,
            L"Raskulls PC needs the extracted base-game files.\n\n"
            L"Select the folder containing default.xex and the game asset folders.\n"
            L"Original XBLA package extraction is not supported by this standalone wizard.",
            L"Raskulls PC - First-time setup (1/3)",
            MB_OKCANCEL | MB_ICONINFORMATION | MB_SETFOREGROUND);
        if (action != IDOK) return false;
        const fs::path source = pickFolder();
        if (source.empty()) return false;
        if (!fs::is_directory(source))
            throw std::runtime_error("Select an extracted base-game folder.");
        game = import(source, expected); // Validates default.xex hash and assets.
        firstTime = true;
    }
    if (!externalUpdateRoot) {
        const fs::path installedUpdate = root / L"update";
        if (!fs::exists(installedUpdate)) {
            const int action = MessageBoxW(nullptr,
                L"Title Update 2 is required for this build.\n\n"
                L"Select the EXTRACTED TU2 folder containing default.xexp, "
                L"StringTable and SFX.\n\n"
                L"This folder will be copied into your Raskulls PC installation.",
                L"Raskulls PC - First-time setup (2/3)",
                MB_OKCANCEL | MB_ICONINFORMATION | MB_SETFOREGROUND);
            if (action != IDOK) return false;
            const fs::path selected = pickFolder();
            if (selected.empty()) return false;
            installUpdate(selected, game);
            firstTime = true;
        } else {
            ensurePatch(game, installedUpdate);
        }
    }
    if (firstTime || reconfigure) {
        MessageBoxW(nullptr,
            L"You can optionally add Reinforcements 1 and 2 now.\n"
            L"Choose the original Xbox 360 DLC package files (do NOT extract them).\n"
            L"Select No to skip either DLC.\n\n"
            L"Press F4 in-game for display, graphics, audio and controller settings.",
            L"Raskulls PC - Optional content (3/3)",
            MB_OK | MB_ICONINFORMATION | MB_SETFOREGROUND);
        promptDlc(L"Select Raskulls Reinforcements 1 package",
                  L"Install Reinforcements 1?\n\nChoose Yes to select its original DLC package.",
                  kDlc1);
        promptDlc(L"Select Raskulls Reinforcements 2 package",
                  L"Install Reinforcements 2?\n\nChoose Yes to select its original DLC package.",
                  kDlc2);
    }
    return true;
}
} // namespace raskulls_standalone
