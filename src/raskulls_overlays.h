#pragma once
#include <rex/ui/ui_system.h>
#include <rex/settings_registry.h>
#include <rex/path_settings.h>
#include <imgui.h>
#include <array>
#include <memory>
#include <string>
#include <cstdlib>
#include <algorithm>

namespace raskulls_ui {
class Settings final : public rex::ui::DialogBase {
    std::string status_;
    std::string get(const char* key) {
        auto value=REX_SETTINGS().Find(key);
        return value ? (*value)->GetText() : "";
    }
    void set(const char* key,const std::string& value) {
        auto r=REX_SETTINGS().SetText(key,value);
        status_=r?"Changes applied. Click Save to keep them.":r.error().message;
    }
    void saveSettings() {
        auto result = REX_SETTINGS().Save(REX_PATHS().config_file.Get());
        status_ = result ? "Settings saved." : result.error().message;
    }
    bool colorDirty_ = false;
    bool colorActive_ = false;
    void changeColor(const char* key, float value) {
        auto result = REX_SETTINGS().SetText(key, std::to_string(value));
        if (result) {
            colorDirty_ = true;
        } else {
            status_ = result.error().message;
        }
    }
    void colorSlider(const char* label, const char* key, float low, float high) {
        auto text = get(key);
        if (text.empty()) return;
        float value = std::strtof(text.c_str(), nullptr);
        if (ImGui::SliderFloat(label, &value, low, high, "%.2f", ImGuiSliderFlags_AlwaysClamp)) {
            changeColor(key, value);
        }
        colorActive_ |= ImGui::IsItemActive();
    }
    void outputColor() {
        if (get("gpu.d3d12.output_gamma").empty()) return;
        ImGui::Separator();
        ImGui::TextUnformatted("Output color");
        colorSlider("Gamma", "gpu.d3d12.output_gamma", 0.50f, 2.00f);
        if (ImGui::IsItemHovered())
            ImGui::SetTooltip("1.00 is neutral. Higher values darken midtones.");
        colorSlider("Brightness", "gpu.d3d12.output_brightness", -0.25f, 0.25f);
        colorSlider("Contrast", "gpu.d3d12.output_contrast", 0.0f, 2.0f);
        colorSlider("Saturation", "gpu.d3d12.output_saturation", 0.0f, 2.0f);
        if (ImGui::Button("Reset color settings")) {
            rex::SettingsBatch batch;
            changeColor("gpu.d3d12.output_gamma", 1.0f);
            changeColor("gpu.d3d12.output_brightness", 0.0f);
            changeColor("gpu.d3d12.output_contrast", 1.0f);
            changeColor("gpu.d3d12.output_saturation", 1.0f);
        }
        ImGui::SameLine();
        ImGui::TextDisabled("Color edits save all settings.");
    }
    void toggle(const char* label,const char* key){
        auto text=get(key);if(text.empty())return;
        bool v=text=="true"||text=="1";
        if(ImGui::Checkbox(label,&v))set(key,v?"true":"false");
    }
    void number(const char* label,const char* key,float lo,float hi,const char* fmt){
        auto text=get(key);if(text.empty())return;
        float value=std::strtof(text.c_str(),nullptr);
        if(ImGui::SliderFloat(label,&value,lo,hi,fmt))set(key,std::to_string(value));
    }
    void scale(){
        auto text=get("gpu.resolution_scale_x");if(text.empty())return;
        int v=std::clamp(std::atoi(text.c_str()),1,3);
        if(ImGui::SliderInt("Internal resolution scale (restart)",&v,1,3,"%dx")){
            rex::SettingsBatch batch;set("gpu.resolution_scale_x",std::to_string(v));set("gpu.resolution_scale_y",std::to_string(v));
        }
    }
    void resolution(){
        auto current=get("ui.video_mode_width")+" x "+get("ui.video_mode_height");
        if(ImGui::BeginCombo("Game video mode (restart)",current.c_str())){
            constexpr const char* labels[]={"1280 x 720","1920 x 1080","2560 x 1440","3840 x 2160"};
            constexpr const char* widths[]={"1280","1920","2560","3840"};
            constexpr const char* heights[]={"720","1080","1440","2160"};
            for(int i=0;i<4;i++)if(ImGui::Selectable(labels[i],current==labels[i])){
                rex::SettingsBatch batch;set("ui.video_mode_width",widths[i]);set("ui.video_mode_height",heights[i]);
            }
            ImGui::EndCombo();
        }
    }
public:
    bool WantsExclusiveInput() const override{return true;}
    bool Draw(ImGuiIO&) override {
        colorActive_ = false;
        ImGui::SetNextWindowSize(ImVec2(570,475),ImGuiCond_FirstUseEver);
        bool open=true;
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding,10.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding,5.0f);
        if(ImGui::Begin("Raskulls PC | Settings (F4)",&open,ImGuiWindowFlags_NoCollapse)){
            ImGui::TextColored(ImVec4(0.95f,0.70f,0.30f,1.0f),"RASKULLS PC");
            ImGui::TextDisabled("Direct3D 12 | Player settings");ImGui::Separator();
            if(ImGui::BeginTabBar("RaskullsTabs")){
                if(ImGui::BeginTabItem("Display")){
                    toggle("Fullscreen","ui.fullscreen");toggle("VSync","gpu.vsync");
                    resolution();number("Frame cap (0 = unlimited)","gpu.frame_limit",0,120,"%.0f FPS");
                    ImGui::TextWrapped("Higher frame limits are experimental. The game may still have its own cap.");ImGui::EndTabItem();
                }
                if(ImGui::BeginTabItem("Graphics")){
                    ImGui::TextUnformatted("Renderer: Direct3D 12");scale();
                    int af=std::atoi(get("gpu.anisotropic_override").c_str());
                    if(ImGui::SliderInt("Anisotropic filtering (-1 = game)",&af,-1,5))set("gpu.anisotropic_override",std::to_string(af));
                    ImGui::TextDisabled("0 = off; 1 to 5 = 1x to 16x");
                    outputColor();
                    ImGui::EndTabItem();
                }
                if(ImGui::BeginTabItem("Audio")){
                    number("Volume","apu.gain",0,1,"%.2f");toggle("Mute","apu.mute");toggle("Mute when unfocused","apu.mute_unfocused");ImGui::EndTabItem();
                }
                if(ImGui::BeginTabItem("Controller")){
                    toggle("Vibration","hid.vibration");number("Left stick deadzone","hid.left_stick_deadzone",0,0.5f,"%.2f");number("Right stick deadzone","hid.right_stick_deadzone",0,0.5f,"%.2f");ImGui::EndTabItem();
                }
                ImGui::EndTabBar();
            }
            ImGui::Separator();
            if(!REX_SETTINGS().GetRestartPending().empty())ImGui::TextColored(ImVec4(1,0.7f,0.25f,1),"Restart required for some changes.");
            if(ImGui::Button("Save settings")){
                colorDirty_ = false;
                saveSettings();
            }
            ImGui::SameLine();if(ImGui::Button("Close"))open=false;
            ImGui::TextWrapped("%s",status_.c_str());
            ImGui::TextDisabled("F6: frame overlay | F8: advanced settings");
        }
        ImGui::End();
        ImGui::PopStyleVar(2);
        // Keep disk writes out of the continuous slider drag.
        if (colorDirty_ && (!colorActive_ || !open)) {
            colorDirty_ = false;
            saveSettings();
        }
        return open;
    }
};
class Performance final : public rex::ui::DialogBase {
    std::array<float,120> samples_{};int next_=0,count_=0;
public:
    bool Draw(ImGuiIO& io) override {
        float ms=io.DeltaTime*1000.f;
        if(ms>0&&ms<1000){samples_[next_]=ms;next_=(next_+1)%static_cast<int>(samples_.size());count_=std::min(count_+1,static_cast<int>(samples_.size()));}
        ImGui::SetNextWindowPos(ImVec2(12,12),ImGuiCond_Always);
        ImGui::SetNextWindowBgAlpha(.83f);
        if(ImGui::Begin("Raskulls performance",nullptr,ImGuiWindowFlags_NoDecoration|ImGuiWindowFlags_AlwaysAutoResize|ImGuiWindowFlags_NoInputs|ImGuiWindowFlags_NoSavedSettings|ImGuiWindowFlags_NoFocusOnAppearing|ImGuiWindowFlags_NoNav)){
            ImGui::TextColored(ImVec4(.4f,.9f,.6f,1),"%.1f FPS",io.Framerate);
            ImGui::Text("UI frame time: %.2f ms",ms);
            ImGui::PlotLines("##frametime",samples_.data(),count_,count_==static_cast<int>(samples_.size())?next_:0,nullptr,0.f,50.f,ImVec2(200,45));
            ImGui::TextDisabled("Overlay cadence | F6 to hide");
        }
        ImGui::End();return true;
    }
};
inline std::unique_ptr<rex::ui::IDialog> makeSettings(rex::ui::IUISystem&){return std::make_unique<Settings>();}
inline std::unique_ptr<rex::ui::IDialog> makePerformance(rex::ui::IUISystem&){return std::make_unique<Performance>();}
inline rex::Result<void> install(rex::ui::IUISystem& ui){
    // Move the existing SDK hotkeys out of the way. No game entitlement settings are changed.
    auto s=REX_SETTINGS().SetText("ui.bind.settings","F8");if(!s)return s;
    auto d=REX_SETTINGS().SetText("ui.bind.debug","F3");if(!d)return d;
    static constexpr rex::ui::OverlayConfig overlays[]={
        {"raskulls_settings",{rex::VirtualKey::kF4},makeSettings},
        {"raskulls_performance",{rex::VirtualKey::kF6},makePerformance}
    };
    return ui.AddOverlays(overlays);
}
}
