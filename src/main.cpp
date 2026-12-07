#include "generated/skull_init.h"
#include <rex/app/title_app.h>
#include <rex/kernel/title_runtime.h>
#include <rex/xam/content_manager.h>
#include <filesystem>
#include <fstream>
#include <cstdio>
#include "raskulls_setup.h"
#include "raskulls_overlays.h"

class SkullApp : public rex::app::TitleApp {
public:
    SkullApp() : TitleApp("skull", kPPCImageConfig) {}
protected:
    rex::Result<void> OnInit() override {
        auto base=rex::app::TitleApp::OnInit();if(!base)return base;
        return raskulls_ui::install(GetUI());
    }
    rex::Result<void> OnTitleLaunch(rex::kernel::TitleRuntime& title) override {
        std::ofstream log(raskulls_setup::root / "raskulls_content.txt");
        const auto package = raskulls_setup::root / "raskulls_package";
        if (!std::filesystem::is_regular_file(package)) {
            log << "Original package not found.\n";
            return rex::Ok();
        }
        auto& content = title.GetContentManager();
        auto info = content.InspectPackage(package);
        if (!info) { log << "Package inspection failed.\n"; return rex::Ok(); }
        if (info->title_id != 0x58410920) { log << "Incorrect game package.\n"; return rex::Ok(); }
        for (const auto& installed : content.ListInstalledPackages()) {
            if (installed.info.content_id == info->content_id) {
                log << "Package already installed.\n"; return rex::Ok();
            }
        }
        rex::xam::InstallOptions options;
        options.require_running_title = true;
        options.extract = false;
        auto result = content.InstallContent(package, options);
        log << (result ? "Package installation successful.\n" : "Package installation failed.\n");
        return rex::Ok();
    }
};

static int SkullMain(SkullApp& app, const rex::CLIArgList& args) {
    using namespace raskulls_setup;
    try {
        root=exeRoot();
        // Keep relative paths in the same location even when launched by a manager.
        fs::current_path(root);
        const auto expected=expectedHash();
        const bool prepare=args.Has("prepare");
        fs::path game;
        if(prepare){
            const auto source=args.Get("prepare");
            if(!source || source->empty())throw std::runtime_error("Use --prepare=PATH to select a package or extracted folder.");
            std::fprintf(stdout,"Preparing Raskulls game files...\n");std::fflush(stdout);
            game=import(fs::u8path(source->begin(),source->end()),expected);
            verifyAssets(game,expected);
            std::fprintf(stdout,"Game files verified.\n");std::fflush(stdout);
            return 0;
        }
        game=locate(expected,true);
        if(game.empty()){
            auto source=prompt();if(source.empty())return 0;
            game=import(source,expected);
        }
        std::vector<std::string> forwarded;
        const auto all=args.GetAll();
        for(size_t i=0;i<all.size();++i){
            if(all[i]=="--title.game_root" || all[i]=="--game_data_root"){
                if(i+1<all.size()&&!all[i+1].starts_with("--"))++i;
                continue;
            }
            if(all[i].starts_with("--title.game_root=")||all[i].starts_with("--game_data_root="))continue;
            forwarded.push_back(all[i]);
        }
        forwarded.push_back("--title.game_root="+utf8(game));
        auto options=rex::CLIArgList::Parse(forwarded);
        if(app.Init(options)&&app.LaunchTitle())app.Run();
        return app.Shutdown();
    }catch(const std::exception& e){
        if(args.Has("prepare")){std::fprintf(stderr,"Raskulls setup: %s\n",e.what());
            if(!root.empty()){std::ofstream log(root / "setup-error.log");log<<e.what()<<'\n';}
        }else MessageBoxW(nullptr,wide(e.what()).c_str(),L"Raskulls PC - Setup error",MB_OK|MB_ICONERROR|MB_SETFOREGROUND);
        return 1;
    }
}
REX_TITLE_APP_MAIN(SkullApp, SkullMain)
