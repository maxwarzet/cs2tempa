#include "menu.h"
#include "../config/config.h"
#include "test.hpp"
#include "../config/config.h"
#include <iostream>
#include <vector>
#include "../config/configmanager.h"
#include "../keybinds/keybinds.h"
#include "../utils/logging/log.h"
#include "../../../external/imgui/imgui_internal.h"
#include "../../../external/imgui/imgui_impl_win32.h"
#include <d3d9.h>
#include <tchar.h>
#include "../../../external/imgui/imgui.h"
#include "../interfaces/interfaces.h"
#include "../hooks/hooks.h"
#include "../../../external/imgui/sex.hpp"
#include "bites.h"
#include <D3DX11tex.h>
#pragma comment(lib, "D3DX11.lib")
#pragma once
#include <d3d11.h>

#include <iostream>
#include <vector>
#include <array>
#include <string>
#include <map>

// Глобальный map для хранения иконок по имени
std::map<std::string, ID3D11ShaderResourceView*> g_icons;

// Размеры картинок (добавьте сюда все, что есть в bites.h)
extern unsigned const char background[];
extern unsigned int background_size;
extern unsigned const char background2[];
extern unsigned int background2_size;
extern unsigned const char checkboxBG[];
extern unsigned int checkboxBG_size;
// Если есть другие картинки, добавьте их сюда аналогично

// Функция загрузки иконок из bites.h
void LoadIcons(ID3D11Device* device) {
    struct IconData {
        const char* name;
        const void* data;
        size_t size;
    };
    std::vector<IconData> iconsData = {
        {"background", background, sizeof(background)},
        {"background2", background2, sizeof(background2)},
        {"checkboxBG", checkboxBG, sizeof(checkboxBG)},
        // Добавьте другие картинки сюда
    };
    D3DX11_IMAGE_LOAD_INFO info = {};
    ID3DX11ThreadPump* pump = nullptr;
    for (const auto& icon : iconsData) {
        ID3D11ShaderResourceView* srv = nullptr;
        HRESULT hr = D3DX11CreateShaderResourceViewFromMemory(
            device, icon.data, icon.size, &info, pump, &srv, nullptr);
        if (SUCCEEDED(hr) && srv)
            g_icons[icon.name] = srv;
        else
            g_icons[icon.name] = nullptr;
    }
}

struct UITab {
    std::string name;
    int defaultSubtab;
};
struct UISubtab {
    std::string name;
    int parentTab;
};

void ApplyImGuiTheme() {
    ImGui::StyleColorsDark();

    ImGuiStyle& style = ImGui::GetStyle();
    ImVec4* colors = style.Colors;

    ImVec4 primaryColor = ImVec4(0.44f, 0.23f, 0.78f, 1.0f);
    ImVec4 outlineColor = ImVec4(0.54f, 0.33f, 0.88f, 0.7f);

    colors[ImGuiCol_WindowBg] = ImVec4(0.11f, 0.11f, 0.13f, 1.0f);
    colors[ImGuiCol_Border] = ImVec4(0.30f, 0.30f, 0.30f, 1.0f);
    colors[ImGuiCol_FrameBg] = ImVec4(0.11f, 0.11f, 0.13f, 1.0f);
    colors[ImGuiCol_FrameBgHovered] = ImVec4(0.15f, 0.15f, 0.18f, 1.0f);
    colors[ImGuiCol_FrameBgActive] = ImVec4(0.15f, 0.15f, 0.18f, 1.0f);
    colors[ImGuiCol_TitleBg] = ImVec4(0.11f, 0.11f, 0.13f, 1.0f);
    colors[ImGuiCol_TitleBgActive] = ImVec4(0.11f, 0.11f, 0.13f, 1.0f);
    colors[ImGuiCol_PopupBg] = ImVec4(0.11f, 0.11f, 0.13f, 1.0f);

    colors[ImGuiCol_Button] = primaryColor;
    colors[ImGuiCol_ButtonHovered] = ImVec4(0.54f, 0.33f, 0.88f, 1.0f);
    colors[ImGuiCol_ButtonActive] = ImVec4(0.34f, 0.13f, 0.68f, 1.0f);

    colors[ImGuiCol_CheckMark] = ImVec4(0.80f, 0.50f, 1.00f, 1.0f);
    colors[ImGuiCol_SliderGrab] = primaryColor;
    colors[ImGuiCol_SliderGrabActive] = ImVec4(0.54f, 0.33f, 0.88f, 1.0f);

    colors[ImGuiCol_Header] = primaryColor;
    colors[ImGuiCol_HeaderHovered] = ImVec4(0.54f, 0.33f, 0.88f, 1.0f);
    colors[ImGuiCol_HeaderActive] = ImVec4(0.34f, 0.13f, 0.68f, 1.0f);

    colors[ImGuiCol_Separator] = ImVec4(0.34f, 0.13f, 0.68f, 1.0f);
    colors[ImGuiCol_SeparatorHovered] = primaryColor;
    colors[ImGuiCol_SeparatorActive] = ImVec4(0.54f, 0.33f, 0.88f, 1.0f);

    colors[ImGuiCol_Text] = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);

    colors[ImGuiCol_Tab] = ImVec4(0.17f, 0.17f, 0.21f, 1.0f);
    colors[ImGuiCol_TabHovered] = ImVec4(0.44f, 0.23f, 0.78f, 0.8f);
    colors[ImGuiCol_TabActive] = primaryColor;
    colors[ImGuiCol_TabUnfocused] = ImVec4(0.17f, 0.17f, 0.21f, 1.0f);
    colors[ImGuiCol_TabUnfocusedActive] = ImVec4(0.34f, 0.13f, 0.68f, 1.0f);

    colors[ImGuiCol_Border] = outlineColor;
    colors[ImGuiCol_BorderShadow] = ImVec4(0.0f, 0.0f, 0.0f, 0.0f);

    style.WindowRounding = 0.0f;
    style.FrameRounding = 0.0f;
    style.ScrollbarRounding = 0.0f;
    style.GrabRounding = 0.0f;
    style.TabRounding = 0.0f;
    style.ChildRounding = 0.0f;
    style.PopupRounding = 0.0f;

    style.ItemSpacing = ImVec2(8, 4);
    style.FramePadding = ImVec2(4, 3);
    style.WindowPadding = ImVec2(8, 8);

    style.FrameBorderSize = 1.0f;
    style.TabBorderSize = 1.0f;
    style.WindowBorderSize = 1.0f;
    style.PopupBorderSize = 1.0f;
    style.ChildBorderSize = 1.0f;

    style.GrabMinSize = 7.0f;
}

Menu* Menu::instance = nullptr;

Menu::Menu() {
    instance = this;
    activeTab = 0;
    showMenu = true;
    stack = false;
}


// Глобальные текстуры для фоновых изображений
ID3D11ShaderResourceView* BG = nullptr;
ID3D11ShaderResourceView* BG2 = nullptr;
// Не объявляем widgets::check_box здесь, используем только из sex.hpp

// DPI select настройка (как в оригинале)
// widgets::dpi_select уже определён в sex.hpp, но для удобства добавим ImGui::Combo в меню

void Menu::init(HWND& window, ID3D11Device* pDevice, ID3D11DeviceContext* pContext, ID3D11RenderTargetView* mainRenderTargetView) {
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags = ImGuiConfigFlags_NoMouseCursorChange;

    ImGui_ImplWin32_Init(window);
    ImGui_ImplDX11_Init(pDevice, pContext);

    //ApplyImGuiTheme();

    io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\arial.ttf", 16.0f, NULL, io.Fonts->GetGlyphRangesCyrillic());

    // Загружаем иконки из bites.h
    LoadIcons(pDevice);
    // Загрузка текстур как в оригинале
    D3DX11_IMAGE_LOAD_INFO iInfo = {};
    ID3DX11ThreadPump* threadPump = nullptr;
    D3DX11CreateShaderResourceViewFromMemory(pDevice, background, sizeof(background), &iInfo, threadPump, &BG, 0);
    D3DX11CreateShaderResourceViewFromMemory(pDevice, background2, sizeof(background2), &iInfo, threadPump, &BG2, 0);
    D3DX11CreateShaderResourceViewFromMemory(pDevice, checkboxBG, sizeof(checkboxBG), &iInfo, threadPump, &widgets::check_box, 0);

    std::cout << "initialized menu\n";
}



// Кастомные слайдеры
void CustomSlider(const char* label, float* v, float v_min, float v_max, bool checker_bool)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    const ImGuiID id = window->GetID(label);
    static std::map<ImGuiID, int> anim_state;
    auto posSlider = ImGui::GetCursorScreenPos();
    if (checker_bool)
    {
        ImGui::SliderFloat(label, v, v_min, v_max, "%.0f");
    }
    else
    {
        ImGui::BeginDisabled(true);
        ImGui::SliderFloat(label, v, v_min, v_max, "");
        ImGui::EndDisabled();
        ImGui::GetForegroundDrawList()->AddRectFilled(ImVec2(posSlider.x + 16, posSlider.y), ImVec2(posSlider.x + 180, posSlider.y + 37), ImColor(22, 22, 22, 155));
    }
}

void CustomSliderInt(const char* label, int* v, float v_min, float v_max, bool checker_bool)
{
    ImGuiWindow* window = ImGui::GetCurrentWindow();
    const ImGuiID id = window->GetID(label);
    static std::map<ImGuiID, int> anim_state;
    auto posSlider = ImGui::GetCursorScreenPos();
    if (checker_bool)
    {
        ImGui::SliderInt(label, v, v_min, v_max);
    }
    else
    {
        ImGui::BeginDisabled(true);
        ImGui::SliderInt(label, v, v_min, v_max, "");
        ImGui::EndDisabled();
        ImGui::GetForegroundDrawList()->AddRectFilled(ImVec2(posSlider.x + 16, posSlider.y), ImVec2(posSlider.x + 180, posSlider.y + 37), ImColor(22, 22, 22, 155));
    }
}

void RenderLegitbotTab() {
    ImGui::Checkbox("test", &espBox);
    ImGui::SliderInt("test2", &chamsIntensity, 0, 255);
    // Добавьте сюда остальные элементы для Legitbot
}

void RenderLegitbotRightPanel() {
    // Добавьте сюда элементы для правой панели Legitbot
}

void RenderVisualsTab() {
    ImGui::Checkbox("ESP Box", &Config::esp);
    //ImGui::ColorEdit4("Box Color", (float*)&Config::espColor);
    ImGui::Checkbox("Health Bar",  &Config::showHealth);
    ImGui::Checkbox("Name",  &Config::showNameTags);
    ImGui::Checkbox("Team Check", &Config::teamCheck);
    // Добавьте сюда остальные элементы для Visuals
}

void RenderVisualsRightPanel() {
    ImGui::Text("Visuals options");
    // Добавьте сюда элементы для правой панели Visuals
}

void RenderMiscTab() {
    ImGui::SliderFloat("Fov view model", &Config::ifov, 60.f, 90.f);
    ImGui::SliderFloat("X", &Config::viewx, -20.f, 20.f);
    ImGui::SliderFloat("Y", &Config::viewy, -20.f, 20.f);
    ImGui::SliderFloat("Z", &Config::viewz, -20.f, 20.f);
    // Добавьте сюда остальные элементы для Misc
}

void RenderMiscRightPanel() {
    ImGui::Text("Misc options");
    ImGui::Combo("DPI scale", &widgets::dpi_select, "dpi 1 0.75\0dpi 1\0dpi 1.25\0dpi 1.5", 4);
    // Добавьте сюда элементы для правой панели Misc
}

void RenderSkinsTab() {
    // Добавьте сюда остальные элементы для Skins
}

void RenderSkinsRightPanel() {
    // Добавьте сюда элементы для правой панели Skins
}

void RenderConfigsTab() {
    // Добавьте сюда элементы для управления конфигами
}

void RenderConfigsRightPanel() {
    // Добавьте сюда элементы для правой панели Configs
}

void Menu::render() {
    float dpi_scale = 1.0f;
    switch (widgets::dpi_select) {
        case 0: dpi_scale = 0.75f; break;
        case 1: dpi_scale = 1.0f; break;
        case 2: dpi_scale = 1.25f; break;
        case 3: dpi_scale = 1.5f; break;
    }

    if (!showMenu) return;
    if (!BG2) return;

    ImVec2 size2 = ImVec2(472 * dpi_scale, 415 * dpi_scale);
    ImGui::SetNextWindowSize(size2);
    ImGui::Begin("ImGui::Begin", nullptr, ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar);
    auto draw = ImGui::GetWindowDrawList();
    auto pos = ImGui::GetWindowPos();
    draw->AddImage(BG2, pos, ImVec2(pos.x + size2.x, pos.y + size2.y));

    ImGui::SetCursorPos(ImVec2(0, 0));
    ImGui::BeginChild("LeftIcons", ImVec2(55 * dpi_scale, 415 * dpi_scale), true);
    if (ImGui::InvisibleButton("Legitbot", ImVec2(55 * dpi_scale, 45 * dpi_scale))) tab = 0;
    if (ImGui::InvisibleButton("Visuals", ImVec2(55 * dpi_scale, 35 * dpi_scale))) tab = 1;
    if (ImGui::InvisibleButton("Misc", ImVec2(55 * dpi_scale, 45 * dpi_scale))) tab = 2;
    if (ImGui::InvisibleButton("Skins", ImVec2(55 * dpi_scale, 35 * dpi_scale))) tab = 3;
    if (ImGui::InvisibleButton("Configs", ImVec2(55 * dpi_scale, 45 * dpi_scale))) tab = 4;
    ImGui::EndChild();

    ImGui::SetCursorPos(ImVec2(73 * dpi_scale, 23 * dpi_scale));
    ImGui::BeginChild("LeftPanel2", ImVec2(185 * dpi_scale, 375 * dpi_scale));
    switch (tab) {
        case 0: RenderLegitbotTab(); break;
        case 1: RenderVisualsTab(); break;
        case 2: RenderMiscTab(); break;
        case 3: RenderSkinsTab(); break;
        case 4: RenderConfigsTab(); break;
        default: break;
    }
    ImGui::EndChild();

    ImGui::SetCursorPos(ImVec2(271 * dpi_scale, 23 * dpi_scale));
    ImGui::BeginChild("RightPanel", ImVec2(185 * dpi_scale, 375 * dpi_scale));
    switch (tab) {
        case 0: RenderLegitbotRightPanel(); break;
        case 1: RenderVisualsRightPanel(); break;
        case 2: RenderMiscRightPanel(); break;
        case 3: RenderSkinsRightPanel(); break;
        case 4: RenderConfigsRightPanel(); break;
        default: break;
    }
    ImGui::EndChild();

    ImGui::End();
}


void* __fastcall H::hkIsRelativeMouseMode(void* pThisptr, bool bActive) {
    auto res = IsRelativeMouseMode.GetOriginal();
    Menu::sdk = bActive;
    return res(pThisptr, Menu::IsMenuOpen() ? false : bActive);
}

bool __fastcall H::hkMouseInputEnabled(void* rcx) {
    auto res = MouseInputEnabled.GetOriginal();
    return Menu::ShouldBlockMouseInput() ? false : res(rcx);
}


void Menu::toggleMenu() {
    showMenu = !showMenu;
    auto repet = H::IsRelativeMouseMode.GetOriginal();
    repet(I::InputSys, Menu::IsMenuOpen() ? false : Menu::sdk);
}
