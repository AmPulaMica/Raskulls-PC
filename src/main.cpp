#include "generated/skull_init.h"
#include <rex/app/title_app.h>
#include <rex/kernel/title_runtime.h>
#include <rex/xam/content_manager.h>

#include <filesystem>
#include <fstream>
#include <cstdio>
#include <string>
#include <vector>

#include "raskulls_setup.h"
#include "raskulls_overlays.h"
#include "raskulls_standalone_setup.h"

class SkullApp : public rex::app::TitleApp {
public:
    SkullApp() : TitleApp("skull", GetRecompiledModule()) {}

protected:
    rex::Result<void> OnInit() override {
        auto base = rex::app::TitleApp::OnInit();
        if (!base) return base;
        return raskulls_ui::install(GetUI());
    }

    rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
        namespace fs = std::filesystem;

        std::ofstream log(raskulls_setup::root / "raskulls_content.txt");
        auto& content = title.GetContentManager();

        // Install either the optional original game package or a DLC package.
        auto installPackage = [&](const fs::path& package, bool extract) {
            log << "Checking: " << package.filename().string() << '\n';

            auto info = content.InspectPackage(package);
            if (!info) {
                log << "Package inspection failed.\n";
                return;
            }
            if (info->title_id != 0x58410920) {
                log << "Incorrect game Title ID.\n";
                return;
            }

            for (const auto& installed : content.ListInstalledPackages()) {
                if (installed.info.content_id == info->content_id) {
                    log << "Already installed.\n";
                    return;
                }
            }

            rex::xam::InstallOptions options;
            options.require_running_title = true;
            options.extract = extract;

            auto result = content.InstallContent(package, options);
            log << (result ? "Installation successful.\n"
                           : "Installation failed.\n");
        };

        // Keep support for the original optional single-file game package.
        const auto basePackage = raskulls_setup::root / "raskulls_package";
        if (fs::is_regular_file(basePackage)) {
            installPackage(basePackage, false);
        } else {
            log << "Base package absent; using prepared game assets.\n";
        }

        // v0.1.2: Only the two tested Reinforcements DLCs are supported.
        // Never install unrecognized packages merely because they are present.
        const auto dlcDir = raskulls_setup::root / "raskulls_dlc";
        if (!fs::is_directory(dlcDir)) {
            log << "No DLC directory found.\n";
            return rex::Ok();
        }

        constexpr const char* kReinforcements1 =
            "3677BAA6D85608A7FADF57AE19DF8AFA58E91DD558";
        constexpr const char* kReinforcements2 =
            "7D4A18ADD1087EE736C94870BB964CB954AE512D58";

        log << "Scanning supported DLC packages...\n";
        for (const auto& entry : fs::directory_iterator(dlcDir)) {
            if (!entry.is_regular_file()) continue;
            const std::string filename = entry.path().filename().string();
            if (filename == kReinforcements1 || filename == kReinforcements2) {
                installPackage(entry.path(), true);
            } else {
                log << "Skipping unrecognized DLC package: " << filename << '\n';
            }
        }
        log << "DLC installation scan completed.\n";
        return rex::Ok();
    }
};

// Only extracted Title Update 2 files are accepted by Easy Setup.
static void ValidateTU2Folder(const std::filesystem::path& folder) {
    namespace fs = std::filesystem;
    if (!fs::is_directory(folder) ||
        !fs::is_regular_file(folder / "default.xexp") ||
        !fs::is_regular_file(folder / "StringTable" / "stringtable_header.str") ||
        !fs::is_regular_file(folder / "SFX" / "UpdateWaves.xwb")) {
        throw std::runtime_error(
            "Select the extracted Raskulls Title Update 2 folder containing "
            "default.xexp, StringTable and SFX/UpdateWaves.xwb.");
    }
}

static int SkullMain(SkullApp& app, const rex::CLIArgList& args) {
    using namespace raskulls_setup;
    try {
        root = exeRoot();
        // Keep relative paths in the same location even when launched by a manager.
        fs::current_path(root);
        const auto expected = expectedHash();
        const bool prepare = args.Has("prepare");
        fs::path game;

        if (prepare) {
            // RecompLauncher v0.1.2: an extracted base game AND extracted TU2.
            const auto baseArg = args.Get("prepare");
            const auto tuArg = args.Get("tu2");
            if (!baseArg || baseArg->empty()) {
                std::fprintf(stderr, "wrong-input game Select the extracted base-game folder containing default.xex.\n");
                return 2;
            }
            if (!tuArg || tuArg->empty()) {
                std::fprintf(stderr, "wrong-input tu2 Select the extracted Title Update 2 folder.\n");
                return 2;
            }

            const fs::path baseSource = fs::u8path(baseArg->begin(), baseArg->end());
            const fs::path updateSource = fs::u8path(tuArg->begin(), tuArg->end());
            if (!fs::is_directory(baseSource)) {
                std::fprintf(stderr, "wrong-input game Base game must be an extracted folder, not a package file.\n");
                return 2;
            }
            try {
                verifyAssets(baseSource, expected);
            } catch (const std::exception& e) {
                std::fprintf(stderr, "wrong-input game %s\n", e.what());
                return 2;
            }
            try {
                ValidateTU2Folder(updateSource);
            } catch (const std::exception& e) {
                std::fprintf(stderr, "wrong-input tu2 %s\n", e.what());
                return 2;
            }

            std::fprintf(stdout, "progress 0.1 Validated base game and TU2\n");
            std::fflush(stdout);
            game = import(baseSource, expected);
            verifyAssets(game, expected);
            std::fprintf(stdout, "progress 0.5 Prepared base game files\n");
            std::fflush(stdout);

            // Persist an independent copy of the user's extracted update.
            // Do not require the user to keep the original selected folder.
            const fs::path updateDest = root / "update";
            if (!fs::exists(updateDest)) {
                const auto stagePath = root / (
                    L".tu2-stage-" + std::to_wstring(GetCurrentProcessId()) +
                    L"-" + std::to_wstring(GetTickCount64()));
                if (!fs::create_directory(stagePath))
                    throw std::runtime_error("Cannot create a temporary TU2 staging directory.");
                Stage stage{stagePath};
                copyTree(updateSource, stagePath);
                ValidateTU2Folder(stagePath);
                fs::rename(stagePath, updateDest);
                stage.path.clear();
            } else {
                ValidateTU2Folder(updateDest);
                // Reject a different TU2 rather than silently mixing versions.
                if (hashFile(updateSource / "default.xexp") !=
                    hashFile(updateDest / "default.xexp"))
                    throw std::runtime_error("A different TU2 patch is installed. Back up or move the existing update folder before changing it.");
            }

            // ReXGlue 0.13.1 needs default.xexp next to default.xex at runtime.
            const fs::path installedPatch = game / "default.xexp";
            const fs::path sourcePatch = updateDest / "default.xexp";
            if (fs::exists(installedPatch)) {
                if (hashFile(installedPatch) != hashFile(sourcePatch))
                    throw std::runtime_error("The installed default.xexp differs from the selected TU2 patch.");
            } else {
                fs::copy_file(sourcePatch, installedPatch);
            }

            std::fprintf(stdout, "progress 1.0 Prepared extracted TU2 and patched-game assets\n");
            std::fprintf(stdout, "Raskulls v0.1.2 setup completed.\n");
            std::fflush(stdout);
            return 0;
        }

        game = locate(expected, true);
        // Direct skull.exe launches get the integrated content wizard.
        // RecompLauncher --prepare/--tu2 above is deliberately unchanged.
        const auto all = args.GetAll();
        bool externalUpdateRoot = false;
        for (const auto& a : all) {
            if (a == "--title.update_root" ||
                a.starts_with("--title.update_root=")) {
                externalUpdateRoot = true;
                break;
            }
        }
        const bool configureStandalone = args.Has("standalone-setup");
        if (!raskulls_standalone::ensureStandaloneContent(
                game, expected, configureStandalone, externalUpdateRoot))
            return 0; // User cancelled a folder picker.

        std::vector<std::string> forwarded;
        for (size_t i = 0; i < all.size(); ++i) {
            // Consumed by the native setup wizard, not by ReXGlue's options.
            if (all[i] == "--standalone-setup" ||
                all[i].starts_with("--standalone-setup=")) continue;
            if (all[i] == "--title.game_root" || all[i] == "--game_data_root") {
                if (i + 1 < all.size() && !all[i + 1].starts_with("--")) ++i;
                continue;
            }
            if (all[i].starts_with("--title.game_root=") ||
                all[i].starts_with("--game_data_root=")) continue;
            forwarded.push_back(all[i]);
        }
        forwarded.push_back("--title.game_root=" + utf8(game));
        // Standalone launches also use the locally imported TU2 resources.
        // An explicitly provided update_root (e.g. for development) wins.
        bool updateRootProvided = false;
        for (const auto& a : forwarded) {
            if (a == "--title.update_root" ||
                a.starts_with("--title.update_root=")) {
                updateRootProvided = true;
                break;
            }
        }
        if (!updateRootProvided && fs::is_directory(root / "update"))
            forwarded.push_back("--title.update_root=" + utf8(root / "update"));
        auto options = rex::CLIArgList::Parse(forwarded);
        if (app.Init(options) && app.LaunchTitle()) app.Run();
        return app.Shutdown();
    } catch (const std::exception& e) {
        if (args.Has("prepare")) {
            std::fprintf(stderr, "Raskulls setup: %s\n", e.what());
            if (!root.empty()) {
                std::ofstream log(root / "setup-error.log");
                log << e.what() << '\n';
            }
        } else {
            MessageBoxW(nullptr, wide(e.what()).c_str(),
                        L"Raskulls PC - Setup error",
                        MB_OK | MB_ICONERROR | MB_SETFOREGROUND);
        }
        return 1;
    }
}

REX_TITLE_APP_MAIN(SkullApp, SkullMain)
