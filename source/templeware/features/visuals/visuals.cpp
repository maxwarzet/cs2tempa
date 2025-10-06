#include "visuals.h"
#include <algorithm>
#include <iostream>
#include <unordered_map>
#include "../../hooks/hooks.h"
// #include "../../players/players.h"
#include "../../utils/memory/patternscan/patternscan.h"
#include "../../utils/memory/gaa/gaa.h"
#include "../../../../external/imgui/imgui.h"
#include "../../interfaces/interfaces.h"
#include "../../config/config.h"
#include "../../menu/menu.h"
using namespace Esp;

LocalPlayerCached cached_local;
std::vector<PlayerCache> cached_players;
static std::unordered_map<int, float> animated_health; // handle index -> animated health
static std::unordered_map<int, float> prev_player_hp; // handle index -> previous animated health

void Visuals::init() {
    viewMatrix.viewMatrix = (viewmatrix_t*)M::getAbsoluteAddress(M::patternScan("client", "48 8D 0D ? ? ? ? 48 C1 E0 06"), 3, 0);
}

void Esp::cache()
{
    if (!I::EngineClient->valid())
        return;

    /*  Old method READ ME
    * @ // @here: manually cache once all existing entitys
        // to avoid issues when injecting mid game and hkAddEnt not called by game on existing Entity's

       int highest_index = I::GameEntity->Instance->GetHighestEntityIndex();
        for (int i = 1; i <= highest_index; i++) {
            auto entity = I::GameEntity->Instance->Get(i);
            if (!entity)
                continue;

            uintptr_t entityPointer = reinterpret_cast<uintptr_t>(entity);

            SchemaClassInfoData_t* entityInfo = nullptr;
            GetSchemaClassInfo(entityPointer, &entityInfo);
            if (!entityInfo) continue;

            if (strcmp(entityInfo->szName, "C_CSPlayerPawn") == 0) {
                bool exists = std::any_of(Players::pawns.begin(), Players::pawns.end(),
                    [&](const C_CSPlayerPawn& pawn) { return pawn.getAddress() == entityPointer; });
                if (!exists) {
                    Players::pawns.emplace_back(entityPointer);
                    std::cout << "Added pawn " << Players::pawns.size() << "\n";
                }
                continue;
            }

            if (strcmp(entityInfo->szName, "CCSPlayerController") == 0) {
                bool exists = std::any_of(Players::controllers.begin(), Players::controllers.end(),
                    [&](const CCSPlayerController& controller) { return controller.getAddress() == entityPointer; });
                if (!exists) {
                    Players::controllers.emplace_back(entityPointer);
                }
                continue;
            }
    }*/

    cached_players.clear();

    int nMaxHighestEntity = I::GameEntity->Instance->GetHighestEntityIndex();

    for (int i = 1; i <= nMaxHighestEntity; i++)
    {
        auto Entity = I::GameEntity->Instance->Get(i);
        if (!Entity)
            continue;

        if (!Entity->handle().valid())
            continue;

        SchemaClassInfoData_t* _class = nullptr;
        Entity->dump_class_info(&_class);
        if (!_class)
            continue;

        const uint32_t hash = HASH(_class->szName);

        PlayerType_t type = none;

        if (hash == HASH("CCSPlayerController"))
        {

            type = none; int health = 0;
            Vector_t position; Vector_t viewOffset;
            const char* name = "none"; const char* weapon_name = "none";

            CCSPlayerController* Controller = reinterpret_cast<CCSPlayerController*>(Entity);
            if (!Controller)
                continue;

            if (!Controller->m_hPawn().valid())
                continue;

            //@handle caching local player 
            if (Controller->IsLocalPlayer()) {
                auto LocalPlayer = I::GameEntity->Instance->Get<C_CSPlayerPawn>(Controller->m_hPawn().index());
                if (!LocalPlayer) {
                    cached_local.reset();
                    continue;
                }

                cached_local.alive = LocalPlayer->m_iHealth() > 0;
                if (LocalPlayer->m_iHealth() > 0) {
                    cached_local.poisition = LocalPlayer->m_vOldOrigin();
                    cached_local.health = LocalPlayer->m_iHealth();
                    cached_local.handle = LocalPlayer->handle().index();
                    cached_local.team = LocalPlayer->m_iTeamNum();
                }
                else {
                    cached_local.reset();
                }
            }
            else // @handle only players
            {
                auto Player = I::GameEntity->Instance->Get<C_CSPlayerPawn>(Controller->m_hPawn().index());
                if (!Player)
                    continue;

                if (Player->m_iHealth() <= 0)
                    continue;

                health = Player->m_iHealth();
                name = Controller->getName();
                position = Player->m_vOldOrigin(); viewOffset = Player->m_vecViewOffset();
                /*
                C_CSWeaponBase* active_weapon = Player->GetActiveWeapon();
                if (active_weapon) {
                    auto* weapon_data = active_weapon->Data();
                    if (weapon_data) {
                        const char* m_name = weapon_data->m_szName();
                        if (const char* weapon_prefix = strstr(m_name, "weapon_")) {
                            weapon_name.assign(weapon_prefix + strlen("weapon_"));
                        }
                        else {
                            weapon_name.assign(m_name);
                        }
                        std::transform(weapon_name.begin(), weapon_name.end(), weapon_name.begin(), ::toupper);
                    }
                }
                */


                cached_players.emplace_back(Entity, Player, Player->handle(),
                    type, health, name,
                    weapon_name, position, viewOffset, Player->m_iTeamNum());
            }
        }
    }
}

void DrawESPBox(ImDrawList* drawList, float x, float y, float w, float h, ImU32 color) {
    drawList->AddRect(ImVec2(x - 1, y - 1), ImVec2(x + w + 1, y + h + 1), IM_COL32(0, 0, 0, 102));
    drawList->AddRect(ImVec2(x, y), ImVec2(x + w, y + h), color);
    drawList->AddRect(ImVec2(x + 1, y + 1), ImVec2(x + w - 1, y + h - 1), IM_COL32(0, 0, 0, 102));
}

void DrawBar(ImDrawList* drawList, ImVec2 pos, int length, bool horizontal, ImU32 color, float fraction, int value = -1) {
    float bar_length = std::floor((length - 2) * std::clamp(fraction, 0.f, 1.f));
    ImVec2 size = horizontal ? ImVec2((float)length, 4.f) : ImVec2(4.f, (float)length);
    ImVec2 bar_size = horizontal ? ImVec2(bar_length, 2.f) : ImVec2(2.f, bar_length);
    ImVec2 bar_pos = ImVec2(pos.x + 1, pos.y + 1);
    // фон
    drawList->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), IM_COL32(0, 0, 0, 102));
    // цветна€ часть
    if (horizontal)
        drawList->AddRectFilled(bar_pos, ImVec2(bar_pos.x + bar_length, bar_pos.y + 2.f), color);
    else
        drawList->AddRectFilled(bar_pos, ImVec2(bar_pos.x + 2.f, bar_pos.y + bar_length), color);
    // число
    if (value >= 0 && value <= 93) {
        char buf[8];
        snprintf(buf, sizeof(buf), "%d", value);
        ImVec2 text_pos = horizontal ? ImVec2(pos.x + 2 + bar_length, pos.y + 4) : ImVec2(pos.x + 4, pos.y + bar_length);
        drawList->AddText(text_pos, IM_COL32(255, 255, 255, 255), buf);
    }
}

void Visuals::esp() {
    if (!Config::esp && !Config::showHealth && !Config::espFill && !Config::showNameTags)
        return;

    C_CSPlayerPawn* localPawn = H::oGetLocalPlayer(0);
    if (!localPawn || cached_players.empty())
        return;

    ImDrawList* drawList = ImGui::GetBackgroundDrawList();
    ImVec2 display = ImGui::GetIO().DisplaySize;

    for (const auto& Player : cached_players) {
        if (!Player.handle.valid() || Player.health <= 0 || Player.handle.index() == INVALID_EHANDLE_INDEX)
            continue;
        if (Config::teamCheck && (Player.team_num == cached_local.team))
            continue;

        Vector_t feetPos = Player.position;
        Vector_t headPos = Player.position + Player.viewOffset;
        Vector_t feetScreen, headScreen;
        if (!viewMatrix.WorldToScreen(feetPos, feetScreen) ||
            !viewMatrix.WorldToScreen(headPos, headScreen))
            continue;

        // --- calculate box dimensions (старый стиль) ---
        float boxHeight = (feetScreen.y - headScreen.y) * 1.3f;
        float boxWidth = boxHeight / 2.0f;
        float boxX = ((feetScreen.x + headScreen.x) / 2.0f) - (boxWidth / 2.0f);
        float boxY = headScreen.y - (boxHeight - (feetScreen.y - headScreen.y)) / 2.0f;

        // --- draw box (outline + main) ---

                drawList->AddRect(ImVec2(boxX - 1, boxY - 1), ImVec2(boxX + boxWidth + 1, boxY + boxHeight + 1), IM_COL32(0, 0, 0, 255));
                drawList->AddRect(ImVec2(boxX + 1, boxY + 1), ImVec2(boxX + boxWidth - 1, boxY + boxHeight - 1), IM_COL32(0, 0, 0, 255));
            
            drawList->AddRect(ImVec2(boxX, boxY), ImVec2(boxX + boxWidth, boxY + boxHeight), ImGui::ColorConvertFloat4ToU32(Config::espColor));
        

        // --- HP bar (вертикальный слева от бокса) ---
        if (Config::showHealth) {
            int hp = Player.health;
            if (hp > 100) hp = 100;
            int idx = Player.handle.index();
            float alpha = 1.0f;
            float SPEED_FREQ = 255.0f / 0.3f;
            float frameTime = 1.0f / 60.0f;
            float& prev_hp = prev_player_hp[idx];
            if (prev_hp > hp)
                prev_hp -= SPEED_FREQ * frameTime / 255.0f * 100.0f;
            else
                prev_hp = (float)hp;
            if (prev_hp < hp) prev_hp = (float)hp;
            if (prev_hp < 0) prev_hp = 0;
            ImU32 hpColor = ImGui::ColorConvertFloat4ToU32(Config::healthBarColor);
            ImU32 backColor = IM_COL32(0, 0, 0, (int)(255 * 0.6f));
            float barWidth = 2.0f;
            float barX = boxX - barWidth - 3.0f;
            float barY = boxY;
            float barHeight = boxHeight;
            drawList->AddRectFilled(ImVec2(barX - 1, barY - 1), ImVec2(barX + barWidth + 1, barY + barHeight + 1), backColor);
            drawList->AddRect(ImVec2(barX - 1, barY - 1), ImVec2(barX + barWidth + 1, barY + barHeight + 1), IM_COL32(0, 0, 0, 255));
            if (hp > 0) {
                float filledHeight = barHeight * (prev_hp / 100.0f);
                drawList->AddRectFilled(
                    ImVec2(barX, barY + barHeight - filledHeight),
                    ImVec2(barX + barWidth, barY + barHeight),
                    hpColor
                );
            }
            // “екст HP (если < 100)
            //if (hp < 100) {
            //    char hpText[8];
            //    snprintf(hpText, sizeof(hpText), "%d", hp);
            //    ImVec2 textSize = ImGui::CalcTextSize(hpText);
            //    float filledHeight = barHeight * (prev_hp / 100.0f);
            //    float textX = barX + barWidth / 2 - textSize.x / 2;
            //    float textY = barY + barHeight - filledHeight - textSize.y / 2;
            //    drawList->AddText(ImVec2(textX + 1, textY + 1), IM_COL32(0, 0, 0, 255), hpText);
            //    drawList->AddText(ImVec2(textX, textY), IM_COL32(255, 255, 255, 255), hpText);
            //}
        }

        // --- name tag (над боксом, по центру, всегда мелкий) ---
        if (Config::showNameTags) {
            std::string playerName = Player.name ? Player.name : "";
            if (!playerName.empty()) {
                if (playerName.size() > 15)
                    playerName = playerName.substr(0, 15) + "...";
                ImFont* font = ImGui::GetFont();
                float fontSize = 12.0f; // фиксированный мелкий размер
                ImVec2 nameSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, playerName.c_str());
                float nameX = boxX + (boxWidth - nameSize.x) / 2;
                float nameY = boxY - nameSize.y - 4;
                drawList->AddText(font, fontSize, ImVec2(nameX + 1, nameY + 1), IM_COL32(0, 0, 0, 255), playerName.c_str());
                drawList->AddText(font, fontSize, ImVec2(nameX, nameY), IM_COL32(255, 255, 255, 255), playerName.c_str());
            }
        }
        // --- остальные элементы (брон€, оружие, флаги) ---
        // TODO: armor, weapon, flags
    }
}
