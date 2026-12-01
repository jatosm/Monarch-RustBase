#pragma once

#include <d3d11.h>

#include "imgui/imgui.h"
#include "resources/font.h"
#include "resources/logo_monarch.h"
#include "components.h"
#include "theme.h"
#include "../features/cache.h"
#include "../features/visuals/box.h"
#include "../features/visuals/health.h"
#include "../features/visuals/name.h"
#include "../features/aim.h"
#include "../features/world.h"
#include "../sdk/resources.h"
#include "res_icons.h"
#include "../core/memory.h"
#include "../sdk/offsets.h"
#include <cstdio>
#include <cctype>
#include <string>
#include <vector>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include <Windows.h>
#include <shlobj.h>
#include <cstring>

extern bool g_vsync;
extern int g_fpsCap;
extern bool g_streamProof;
extern int g_menuKeyVk;

namespace Menu {

    ID3D11ShaderResourceView* LoadIconTexture(const unsigned char* png, int len);

    inline ID3D11ShaderResourceView* res_icon(int kind)
    {
        static ID3D11ShaderResourceView* cache[resources::kind_count] = {};
        static bool tried[resources::kind_count] = {};

        if (kind <= 0 || kind >= resources::kind_count)
            return nullptr;

        if (!tried[kind])
        {
            tried[kind] = true;
            if (const char* b64 = res_icons::blob(kind))
            {
                const std::vector<unsigned char> png = res_icons::decode(b64);
                if (!png.empty())
                    cache[kind] = LoadIconTexture(png.data(), (int)png.size());
            }
        }
        return cache[kind];
    }

    inline int imgui_key_to_vk(ImGuiKey k)    {
        if (k >= ImGuiKey_A && k <= ImGuiKey_Z)
            return 'A' + static_cast<int>(k - ImGuiKey_A);
        if (k >= ImGuiKey_0 && k <= ImGuiKey_9)
            return '0' + static_cast<int>(k - ImGuiKey_0);
        if (k >= ImGuiKey_F1 && k <= ImGuiKey_F12)
            return VK_F1 + static_cast<int>(k - ImGuiKey_F1);

        switch (k)
        {
        case ImGuiKey_Tab:         return VK_TAB;
        case ImGuiKey_Space:       return VK_SPACE;
        case ImGuiKey_Insert:      return VK_INSERT;
        case ImGuiKey_Delete:      return VK_DELETE;
        case ImGuiKey_Home:        return VK_HOME;
        case ImGuiKey_End:         return VK_END;
        case ImGuiKey_PageUp:      return VK_PRIOR;
        case ImGuiKey_PageDown:    return VK_NEXT;
        case ImGuiKey_LeftShift:   return VK_LSHIFT;
        case ImGuiKey_RightShift:  return VK_RSHIFT;
        case ImGuiKey_LeftCtrl:    return VK_LCONTROL;
        case ImGuiKey_RightCtrl:   return VK_RCONTROL;
        case ImGuiKey_LeftAlt:     return VK_LMENU;
        case ImGuiKey_RightAlt:    return VK_RMENU;
        case ImGuiKey_CapsLock:    return VK_CAPITAL;
        case ImGuiKey_MouseLeft:   return VK_LBUTTON;
        case ImGuiKey_MouseRight:  return VK_RBUTTON;
        case ImGuiKey_MouseMiddle: return VK_MBUTTON;
        default:                   return 0;
        }
    }

    inline ImGuiKey vk_to_imgui_key(int vk)
    {
        if (vk >= 'A' && vk <= 'Z')
            return static_cast<ImGuiKey>(ImGuiKey_A + (vk - 'A'));
        if (vk >= '0' && vk <= '9')
            return static_cast<ImGuiKey>(ImGuiKey_0 + (vk - '0'));
        if (vk >= VK_F1 && vk <= VK_F12)
            return static_cast<ImGuiKey>(ImGuiKey_F1 + (vk - VK_F1));

        switch (vk)
        {
        case VK_TAB:      return ImGuiKey_Tab;
        case VK_SPACE:    return ImGuiKey_Space;
        case VK_INSERT:   return ImGuiKey_Insert;
        case VK_DELETE:   return ImGuiKey_Delete;
        case VK_HOME:     return ImGuiKey_Home;
        case VK_END:      return ImGuiKey_End;
        case VK_PRIOR:    return ImGuiKey_PageUp;
        case VK_NEXT:     return ImGuiKey_PageDown;
        case VK_LSHIFT:   return ImGuiKey_LeftShift;
        case VK_RSHIFT:   return ImGuiKey_RightShift;
        case VK_LCONTROL: return ImGuiKey_LeftCtrl;
        case VK_RCONTROL: return ImGuiKey_RightCtrl;
        case VK_LMENU:    return ImGuiKey_LeftAlt;
        case VK_RMENU:    return ImGuiKey_RightAlt;
        case VK_CAPITAL:  return ImGuiKey_CapsLock;
        case VK_LBUTTON:  return ImGuiKey_MouseLeft;
        case VK_RBUTTON:  return ImGuiKey_MouseRight;
        case VK_MBUTTON:  return ImGuiKey_MouseMiddle;
        default:          return ImGuiKey_None;
        }
    }
    inline constexpr int MENU_WIDTH = 760;
    inline constexpr int MENU_HEIGHT = 650;
    inline constexpr float MENU_RADIUS = 2.0f;

    inline bool g_boxEsp = false;
    inline int  g_boxStyle = 0;      
    inline int  g_healthStyle = 0;   
    inline ImGuiKey g_freecamKey = ImGuiKey_None;
    inline int  g_freecamKeyVk = 0;

    inline ImGuiKey g_aimKey = ImGuiKey_MouseX2;
    inline int  g_aimKeyVk = VK_XBUTTON2;
    inline int  g_aimMethod = 0;    
    inline int  g_aimHitbox = 0;    
    inline int  g_aimKeyMode = 2;   
    inline float g_aimSmooth = 4.0f;
    inline float g_aimFov = 180.0f;
    inline bool g_aimShowFov = false;
    inline bool g_aimSilent = false;
    inline bool g_aimEnabled = false;
    inline float g_silentFov = 720.0f;
    inline bool g_showSilentFov = false;
    inline bool g_showTracer = true;

    inline bool g_aimMethodOpen = false;
    inline bool g_aimHitboxOpen = false;
    inline bool g_aimKeyMenuOpen = false;
    inline bool g_boxStyleOpen = false;
    inline bool g_healthStyleOpen = false;
    inline bool g_optsOpen = false;
    inline bool g_cfgPopup = false;

    inline ImU32 g_espBoxColor = IM_COL32(255, 255, 255, 255);
    inline ImU32 g_espNameColor = IM_COL32(255, 255, 255, 255);
    inline ImU32 g_espDistanceColor = IM_COL32(235, 235, 242, 255);
    inline ImU32 g_espHealthColor = IM_COL32(96, 200, 120, 255);
    inline ImU32 g_espOreColor = IM_COL32(255, 200, 60, 255);

    inline bool  g_resOn[resources::kind_count] = {};   
    inline bool  g_oreLabels = true;

    inline bool any_res_on()
    {
        for (int k = 1; k < resources::kind_count; ++k)
            if (g_resOn[k]) return true;
        return false;
    }

    inline ImU32 g_resColor[resources::kind_count] = {
        IM_COL32(255, 255, 255, 255),   
        IM_COL32(255, 210, 60, 255),    
        IM_COL32(190, 195, 205, 255),   
        IM_COL32(210, 210, 210, 255),   
        IM_COL32(120, 170, 255, 255),   
        IM_COL32(120, 220, 130, 255),   
        IM_COL32(190, 140, 90, 255),    
        IM_COL32(225, 225, 225, 255),   
        IM_COL32(160, 160, 175, 255),   
        IM_COL32(235, 205, 90, 255),    
        IM_COL32(200, 110, 160, 255),   
        IM_COL32(200, 200, 240, 255),   
        IM_COL32(240, 190, 100, 255),   
        IM_COL32(230, 60, 90, 255),     
        IM_COL32(180, 120, 220, 255),   
        IM_COL32(250, 210, 90, 255),    
        IM_COL32(90, 80, 60, 255),      
        IM_COL32(210, 160, 70, 255),    
        IM_COL32(255, 140, 190, 255) }; 

    inline constexpr int g_espSlots = 5 + resources::kind_count;

    inline ImU32* g_espCols[g_espSlots] = {
        &g_espBoxColor, &g_espNameColor, &g_espHealthColor, &g_espDistanceColor, &g_espOreColor,
        &g_resColor[0],  &g_resColor[1],  &g_resColor[2],  &g_resColor[3],  &g_resColor[4],
        &g_resColor[5],  &g_resColor[6],  &g_resColor[7],  &g_resColor[8],  &g_resColor[9],
        &g_resColor[10], &g_resColor[11], &g_resColor[12], &g_resColor[13], &g_resColor[14],
        &g_resColor[15], &g_resColor[16], &g_resColor[17], &g_resColor[18] };

    inline ImU32 g_espColDefault[g_espSlots] = {
        IM_COL32(255, 255, 255, 255),
        IM_COL32(255, 255, 255, 255),
        IM_COL32(235, 235, 242, 255),
        IM_COL32(96, 200, 120, 255),
        IM_COL32(255, 200, 60, 255),
        IM_COL32(255, 255, 255, 255),
        IM_COL32(255, 210, 60, 255),
        IM_COL32(190, 195, 205, 255),
        IM_COL32(210, 210, 210, 255),
        IM_COL32(120, 170, 255, 255),
        IM_COL32(120, 220, 130, 255),
        IM_COL32(190, 140, 90, 255),
        IM_COL32(225, 225, 225, 255),
        IM_COL32(160, 160, 175, 255),
        IM_COL32(235, 205, 90, 255),
        IM_COL32(200, 110, 160, 255),
        IM_COL32(200, 200, 240, 255),
        IM_COL32(240, 190, 100, 255),
        IM_COL32(230, 60, 90, 255),
        IM_COL32(180, 120, 220, 255),
        IM_COL32(250, 210, 90, 255),
        IM_COL32(90, 80, 60, 255),
        IM_COL32(210, 160, 70, 255),
        IM_COL32(255, 140, 190, 255) };
    inline int   g_colCtx = -1;
    inline ImVec2 g_colCtxPos{};
    inline ImVec2 g_selPos{};

    inline bool  eCtxOpen = false;
    inline int   eCtxTarget = 0;
    inline ImVec2 eCtxPos{};
    inline int   eCtxFrame = -1;

    inline bool  g_espOpen = false;
    inline int   g_espTarget = -1;
    inline ImVec2 g_espAnchor{};
    inline float eh = 0.0f, es = 0.0f, ev = 1.0f, ealpha = 1.0f;
    inline int   g_colTarget = -1;
    inline ImVec2 g_colAnchor{};
    inline float g_colH = 0.0f, g_colS = 0.0f, g_colV = 1.0f, g_colA = 1.0f;

    inline void ClosePopups()
    {
        g_aimMethodOpen = false;
        g_aimHitboxOpen = false;
        g_aimKeyMenuOpen = false;
        g_boxStyleOpen = false;
        g_healthStyleOpen = false;
        g_optsOpen = false;
        g_espOpen = false;
        eCtxOpen = false;
    }
    inline bool g_espName = false;
    inline bool g_espHealth = false;
    inline bool g_espDistance = false;

    inline bool world_to_screen(const float* m, const rust::vector3& p, float w, float h, ImVec2& out)
    {
        const float cx = m[0] * p.x + m[4] * p.y + m[8] * p.z + m[12];
        const float cy = m[1] * p.x + m[5] * p.y + m[9] * p.z + m[13];
        const float cw = m[3] * p.x + m[7] * p.y + m[11] * p.z + m[15];

        if (!(cw > 1.0e-4f))
            return false;

        const float inv = 1.0f / cw;
        out.x = w * 0.5f * (1.0f + cx * inv);
        out.y = h * 0.5f * (1.0f - cy * inv);

        return std::isfinite(out.x) && std::isfinite(out.y);
    }

    inline void RenderOverlays(ImDrawList* dl, int sw, int sh)
    {
        if (!dl || !cache::game_focused())
            return;

        if (g_aimShowFov && g_aimFov > 0.0f)
        {
            const ImVec2 centre((float)sw * 0.5f, (float)sh * 0.5f);
            dl->AddCircle(centre, g_aimFov, IM_COL32(255, 255, 255, 90), 64, 1.0f);
            dl->AddCircle(centre, g_aimFov + 1.0f, IM_COL32(0, 0, 0, 120), 64, 1.0f);
}

        if (g_showSilentFov && g_silentFov > 0.0f)
        {
            const ImVec2 centre((float)sw * 0.5f, (float)sh * 0.5f);
            dl->AddCircle(centre, g_silentFov, IM_COL32(255, 90, 90, 70), 96, 1.0f);
        }
        if (!g_boxEsp && !any_res_on())
            return;

        float view[16]{};
        if (!cache::read_view(view, (float)sw / (float)sh))
            return;

        const auto snap = cache::get();
        if (!snap || !snap->ready)
            return;

        const float W = (float)sw;
        const float H = (float)sh;

        if (g_boxEsp)
        {
        for (const cache::entity& e : snap->players)
        {
            if (e.is_local || !e.has_position || e.dead || e.flags == 0)
                continue;
            const rust::vector3 head = e.head.sane()
                ? e.head
                : rust::vector3{ e.position.x, e.position.y + 1.8f, e.position.z };

            const rust::vector3 feet = e.pelvis.sane()
                ? rust::vector3{ e.pelvis.x, e.pelvis.y - 0.95f, e.pelvis.z }
                : e.position;

            const float height = head.y - feet.y;
            if (!(height > 0.2f && height < 3.0f))
                continue;

            const float half = height * 0.24f;
            const float top_y = head.y - 0.06f;
            const float bot_y = feet.y + 0.06f;

            ImVec2 mn(1.0e9f, 1.0e9f), mx(-1.0e9f, -1.0e9f);
            bool ok = true;

            for (int i = 0; i < 8 && ok; ++i)
            {
                const rust::vector3 corner{
                    head.x + ((i & 1) ? half : -half),
                    (i & 2) ? top_y : bot_y,
                    head.z + ((i & 4) ? half : -half) };

                ImVec2 s{};
                if (!world_to_screen(view, corner, W, H, s))
                {
                    ok = false;
                    break;
                }

                mn.x = s.x < mn.x ? s.x : mn.x;
                mn.y = s.y < mn.y ? s.y : mn.y;
                mx.x = s.x > mx.x ? s.x : mx.x;
                mx.y = s.y > mx.y ? s.y : mx.y;
            }

            if (!ok)
                continue;

            const float bw = mx.x - mn.x;
            const float bh = mx.y - mn.y;

            if (bw < 2.0f || bh < 2.0f)
                continue;
            if (bw > W * 1.5f || bh > H * 1.5f)
                continue;
            if (mx.x < 0.0f || mx.y < 0.0f || mn.x > W || mn.y > H)
                continue;

            if (g_boxStyle == 1)
                visuals::box::draw_corner(dl, mn.x, mn.y, mx.x, mx.y, g_espBoxColor, true);
            else
                visuals::box::draw(dl, mn.x, mn.y, mx.x, mx.y, g_espBoxColor, true);

            if (g_espHealth)
                visuals::health::draw(dl, mn.x, mn.y, mx.x, mx.y,
                                      e.health, e.max_health > 0.01f ? e.max_health : 100.0f, true,
                                      IM_COL32(0, 0, 0, 255), g_healthStyle == 0, true, 1.0f,
                                      g_healthStyle == 1 ? g_espHealthColor : 0);

            if (g_espName && !e.name.empty())
                visuals::text::above(dl, mn.x, mn.y, mx.x, e.name, g_espNameColor);

            if (g_espDistance)
            {
                char dist_buf[32];
                snprintf(dist_buf, sizeof(dist_buf), "%.0fm", e.distance);
                visuals::text::below(dl, mn.x, mx.y, mx.x, dist_buf, g_espDistanceColor);
            }

        }

        }

        if (g_showTracer && Menu::g_aimMethod == 1 && aim::g_have_target.load())
        {
            ImVec2 s{};
            if (world_to_screen(view, aim::g_target.load(), W, H, s))
            {
                dl->AddLine(ImVec2(W * 0.5f, H * 0.5f), s, IM_COL32(255, 90, 90, 140), 1.0f);
                dl->AddCircle(s, 5.0f, IM_COL32(255, 90, 90, 200), 12, 1.0f);
            }
        }


        if (any_res_on())
        {
            int drawn = 0;
            for (const cache::entity& o : snap->ores)
            {
                ImVec2 sp{};
                if (o.has_position && world_to_screen(view, o.position, W, H, sp)) ++drawn;
            }

            cache::ore_visible.store(drawn);

            const rust::vector3 from = snap->local_entity.has_position
                ? snap->local_entity.position
                : rust::vector3{};

            for (const cache::entity& o : snap->ores)
            {
                if (!o.has_position)
                    continue;
                if (o.kind <= 0 || o.kind >= resources::kind_count || !g_resOn[o.kind])
                    continue;

                ImVec2 s{};
                if (!world_to_screen(view, o.position, W, H, s))
                    continue;
                if (s.x < -32.0f || s.y < -32.0f || s.x > W + 32.0f || s.y > H + 32.0f)
                    continue;

                float dist = 0.0f;
                if (from.sane())
                {
                    const float dx = o.position.x - from.x;
                    const float dy = o.position.y - from.y;
                    const float dz = o.position.z - from.z;
                    dist = std::sqrt(dx * dx + dy * dy + dz * dz);
                }

                const ImU32 col = g_resColor[o.kind];

                const float hs = 12.0f;
                if (ID3D11ShaderResourceView* tex = res_icon(o.kind))
                    dl->AddImage((ImTextureID)tex, ImVec2(s.x - hs, s.y - hs * 2.0f), ImVec2(s.x + hs, s.y));
                else
                    dl->AddCircleFilled(ImVec2(s.x, s.y - hs), 4.0f, col);

                if (g_oreLabels)
                {
                    char buf[56];
                    snprintf(buf, sizeof(buf), "%s %.0fm", resources::name((resources::kind)o.kind), dist);
                    visuals::text::below(dl, s.x - 40.0f, s.y + 1.0f, s.x + 40.0f, buf, col);
                }
            }
        }
    }

    inline void RenderMenu(bool open)
    {
        if (!open || !cache::game_focused())
        {
            ClosePopups();
            return;
        }
        static ImVec2 s_pos(60.0f, 50.0f), s_target(60.0f, 50.0f);
        static bool s_drag = false;
        ImGuiIO& io = ImGui::GetIO();
        float dk = io.DeltaTime * 20.0f;
        if (dk > 1.0f) dk = 1.0f;
        if (s_drag)
        {
            s_target.x += io.MouseDelta.x;
            s_target.y += io.MouseDelta.y;
        }

        s_pos.x += (s_target.x - s_pos.x) * dk;
        s_pos.y += (s_target.y - s_pos.y) * dk;
        ImGui::SetNextWindowPos(s_pos, ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2((float)MENU_WIDTH, (float)MENU_HEIGHT), ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, MENU_RADIUS);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(45.0f / 255.0f, 45.0f / 255.0f, 45.0f / 255.0f, 1.0f));
        ImGui::Begin("##menu", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoCollapse);
        {
            const ImVec2 wp = ImGui::GetWindowPos();
            const ImVec2 ws = ImGui::GetWindowSize();
            ImDrawList* dl = ImGui::GetWindowDrawList();

            static float ch = 0.92f, cs = 0.55f, cv = 1.0f, calpha = 1.0f;
            static bool cOpen = false;
            static int cTarget = -1;
            static ImVec2 cAnchor(400.0f, 200.0f);
            static ImU32* const thCols[7] = { &kPink, &kCardBg, &kPanelBg, &kText, &kLine, &kHover, &kTrack };
            static const ImU32 thDefaults[7] = {
                IM_COL32(255, 139, 179, 255), IM_COL32(51, 51, 51, 255), IM_COL32(51, 51, 51, 255), IM_COL32(226, 226, 233, 255),
                IM_COL32(255, 255, 255, 20), IM_COL32(255, 255, 255, 14), IM_COL32(255, 255, 255, 40)
            };
            static bool ctxOpen = false;
            static int ctxTarget = 0;
            static ImVec2 ctxPos;
            static int ctxFrame = -1;

            static int s_sel = 0;

            static bool ms[2] = { true, false };
            static bool g_vs = false, g_notif = true, g_auto = true, g_sp = false;
            static float gA[4] = { 0.0f, 1.0f, 1.0f, 0.0f };
            static float g_fps = 144.0f, g_fpsA = 144.0f;

            static char cfgName[48] = "";
            static char cfgSearch[32] = "";
            static std::vector<std::string> cfgList;
            static bool cfgRefresh = true;
            static std::string cfgSel;
            static float cfgToastT = 0.0f;
            static char cfgToastBody[64] = "";
            static const std::string cfgDir = []
            {
                char p[MAX_PATH] = { 0 };
                SHGetFolderPathA(nullptr, CSIDL_DESKTOPDIRECTORY, nullptr, 0, p);
                return std::string(p) + "\\configs";
            }();

            auto cfgClean = [](const char* buf)
            {
                std::string out;
                for (const char* c = buf; c && *c && out.size() < 40; ++c)
                {
                    if (std::strchr("\\/:*?\"<>|", *c)) continue;
                    out.push_back(*c);
                }
                size_t a = out.find_first_not_of(" \t");
                size_t b = out.find_last_not_of(" \t");
                out = (a == std::string::npos) ? std::string() : out.substr(a, b - a + 1);
                if (out.size() > 4 && out.substr(out.size() - 4) == ".ini") out = out.substr(0, out.size() - 4);
                return out;
            };
            auto saveCfg = [](const std::string& n)
            {
                std::error_code ec;
                std::filesystem::create_directories(cfgDir, ec);
                std::ofstream f(cfgDir + "\\" + n + ".ini", std::ios::trunc);
                if (!f) return;
                f << "keybind " << (ms[0] ? 1 : 0) << "\n";
                f << "watermark " << (ms[1] ? 1 : 0) << "\n";
                f << "vsync " << (g_vs ? 1 : 0) << "\n";
                f << "notifications " << (g_notif ? 1 : 0) << "\n";
                f << "autosave " << (g_auto ? 1 : 0) << "\n";
                f << "streamproof " << (g_sp ? 1 : 0) << "\n";
                f << "fps " << g_fps << "\n";
                f << "esp_box " << (g_boxEsp ? 1 : 0) << "\n";
                f << "esp_name " << (g_espName ? 1 : 0) << "\n";
                f << "esp_health " << (g_espHealth ? 1 : 0) << "\n";
                f << "esp_distance " << (g_espDistance ? 1 : 0) << "\n";
                f << "box_style " << g_boxStyle << "\n";
                f << "health_style " << g_healthStyle << "\n";
                f << "freecam " << 0 << "\n";
                f << "freecam_key " << g_freecamKeyVk << "\n";
                f << "freecam_speed " << 1 << "\n";
                f << "aim " << 0 << "\n";
                f << "aim_key " << g_aimKeyVk << "\n";
                f << "aim_method " << g_aimMethod << "\n";
                f << "aim_hitbox " << g_aimHitbox << "\n";
                f << "aim_smooth " << (int)(g_aimSmooth + 0.5f) << "\n";
                f << "aim_fov " << (int)(g_aimFov + 0.5f) << "\n";
                f << "aim_showfov " << (g_aimShowFov ? 1 : 0) << "\n";
                f << "aim_mode " << g_aimKeyMode << "\n";
                f << "esp_box_col " << (int)(g_espBoxColor & 0x00FFFFFFu) << "\n";
                f << "esp_name_col " << (int)(g_espNameColor & 0x00FFFFFFu) << "\n";
                f << "esp_dist_col " << (int)(g_espDistanceColor & 0x00FFFFFFu) << "\n";
                f << "esp_hp_col " << (int)(g_espHealthColor & 0x00FFFFFFu) << "\n";
                snprintf(cfgToastBody, sizeof(cfgToastBody), "%s.ini", n.c_str());
                cfgToastT = 2.2f;
            };

            const ImVec2 cp0(cAnchor.x - 150.0f, cAnchor.y + 26.0f), cp1(cp0.x + 170.0f, cp0.y + 142.0f);
            const ImVec2 ca(cp0.x + 8.0f, cp0.y + 8.0f), cbb(cp1.x - 8.0f, cp0.y + 94.0f);
            const ImVec2 ch0(ca.x, cp0.y + 102.0f), ch1(cbb.x, cp0.y + 114.0f);
            const ImVec2 ct0(ca.x, cp0.y + 122.0f), ct1(cbb.x, cp0.y + 134.0f);
            if (cOpen)
            {
                ImGui::SetCursorScreenPos(ca);
                ImGui::PushID(560);
                ImGui::InvisibleButton("##svE", ImVec2(cbb.x - ca.x, cbb.y - ca.y));
                if (ImGui::IsItemActive())
                {
                    cs = (io.MousePos.x - ca.x) / (cbb.x - ca.x);
                    cv = 1.0f - (io.MousePos.y - ca.y) / (cbb.y - ca.y);
                    if (cs < 0.0f) cs = 0.0f;
                    if (cs > 1.0f) cs = 1.0f;
                    if (cv < 0.0f) cv = 0.0f;
                    if (cv > 1.0f) cv = 1.0f;
                }
                ImGui::PopID();
                ImGui::SetCursorScreenPos(ch0);
                ImGui::PushID(561);
                ImGui::InvisibleButton("##hueE", ImVec2(ch1.x - ch0.x, ch1.y - ch0.y));
                if (ImGui::IsItemActive())
                {
                    ch = (io.MousePos.x - ch0.x) / (ch1.x - ch0.x);
                    if (ch < 0.0f) ch = 0.0f;
                    if (ch > 1.0f) ch = 1.0f;
                }
                ImGui::PopID();
                ImGui::SetCursorScreenPos(ct0);
                ImGui::PushID(562);
                ImGui::InvisibleButton("##alpE", ImVec2(ct1.x - ct0.x, ct1.y - ct0.y));
                if (ImGui::IsItemActive())
                {
                    calpha = (io.MousePos.x - ct0.x) / (ct1.x - ct0.x);
                    if (calpha < 0.0f) calpha = 0.0f;
                    if (calpha > 1.0f) calpha = 1.0f;
                }
                ImGui::PopID();
            }

            if (g_espOpen)
            {
                const ImVec2 e0(g_espAnchor.x - 150.0f, g_espAnchor.y + 26.0f), e1(e0.x + 170.0f, e0.y + 142.0f);
                const ImVec2 ea(e0.x + 8.0f, e0.y + 8.0f), eb(e1.x - 8.0f, e0.y + 94.0f);
                const ImVec2 eh0(ea.x, e0.y + 102.0f), eh1(eb.x, e0.y + 114.0f);
                const ImVec2 et0(ea.x, e0.y + 122.0f), et1(eb.x, e0.y + 134.0f);

                ImGui::SetCursorScreenPos(ea);
                ImGui::PushID(566);
                ImGui::InvisibleButton("##svE2", ImVec2(eb.x - ea.x, eb.y - ea.y));
                if (ImGui::IsItemActive())
                {
                    es = (io.MousePos.x - ea.x) / (eb.x - ea.x);
                    ev = 1.0f - (io.MousePos.y - ea.y) / (eb.y - ea.y);
                    if (es < 0.0f) es = 0.0f;
                    if (es > 1.0f) es = 1.0f;
                    if (ev < 0.0f) ev = 0.0f;
                    if (ev > 1.0f) ev = 1.0f;
                }
                ImGui::PopID();
                ImGui::SetCursorScreenPos(eh0);
                ImGui::PushID(567);
                ImGui::InvisibleButton("##hueE2", ImVec2(eh1.x - eh0.x, eh1.y - eh0.y));
                if (ImGui::IsItemActive())
                {
                    eh = (io.MousePos.x - eh0.x) / (eh1.x - eh0.x);
                    if (eh < 0.0f) eh = 0.0f;
                    if (eh > 1.0f) eh = 1.0f;
                }
                ImGui::PopID();
                ImGui::SetCursorScreenPos(et0);
                ImGui::PushID(568);
                ImGui::InvisibleButton("##alpE2", ImVec2(et1.x - et0.x, et1.y - et0.y));
                if (ImGui::IsItemActive())
                {
                    ealpha = (io.MousePos.x - et0.x) / (et1.x - et0.x);
                    if (ealpha < 0.0f) ealpha = 0.0f;
                    if (ealpha > 1.0f) ealpha = 1.0f;
                }
                ImGui::PopID();
            }

            if (ImGui::IsMouseClicked(0) && !ImGui::IsAnyItemHovered()
                && io.MousePos.y >= s_pos.y && io.MousePos.y < s_pos.y + 56.0f
                && io.MousePos.x >= s_pos.x && io.MousePos.x < s_pos.x + (float)MENU_WIDTH)
                s_drag = true;
            if (!ImGui::IsMouseDown(0))
                s_drag = false;

            dl->AddLine(ImVec2(wp.x + 190.0f, wp.y), ImVec2(wp.x + 190.0f, wp.y + ws.y), IM_COL32(255, 255, 255, 20));

            static ID3D11ShaderResourceView* s_logo = nullptr;
            if (!s_logo)
                s_logo = LoadIconTexture(LOGO_MONARCH_PNG, (int)LOGO_MONARCH_PNG_SIZE);
            if (s_logo)
            {
                const float LW = 174.0f, LH = 58.0f;
                ImVec2 l0(wp.x + 8.0f, wp.y + 12.0f);
                dl->AddImage((ImTextureID)s_logo, l0, ImVec2(l0.x + LW, l0.y + LH));
            }

            {
                const float topH = 56.0f;
                const float cx = wp.x + 190.0f;
                const float cw = ws.x - 190.0f;
                dl->AddLine(ImVec2(cx, wp.y + topH), ImVec2(wp.x + ws.x, wp.y + topH), IM_COL32(255, 255, 255, 20));

                const ImVec2 s0(cx + 20.0f, wp.y + 12.0f), s1(cx + 110.0f, wp.y + 44.0f);
                ImGui::SetCursorScreenPos(s0);
                ImGui::PushID(1100);
                const bool svClicked = ImGui::InvisibleButton("##save", ImVec2(90.0f, 32.0f));
                const bool svHot = ImGui::IsItemHovered();
                ImGui::PopID();
                dl->AddRectFilled(s0, s1, IM_COL32(255, 255, 255, svHot ? 18 : 8), 4.0f);
                dl->AddRect(s0, s1, IM_COL32(255, 255, 255, svHot ? 55 : 34), 4.0f);
                    dl->AddText(g_iconFont, 14.0f, ImVec2(s0.x + 12.0f, s0.y + 9.0f), IM_COL32(226, 226, 233, 255), ICON_FA_SAVE);
                dl->AddText(g_uiFont, 15.0f, ImVec2(s0.x + 34.0f, s0.y + 8.0f), svHot ? IM_COL32(255, 255, 255, 255) : IM_COL32(226, 226, 233, 255), "Save");
                if (svClicked)
                {

                    std::string nm = cfgSel;
                    if (nm.empty()) nm = cfgClean(cfgName);
                    if (!nm.empty())
                    {
                        saveCfg(nm);
                        cfgSel = nm;
                        cfgName[0] = '\0';
                        cfgRefresh = true;
                    }
                }

                (void)cw;
            }

            {
                const float x0 = wp.x + 200.0f;
                const float x1 = wp.x + ws.x - 10.0f;
                const float colW = (x1 - x0 - 12.0f) * 0.5f;
                const float cL = x0, cR = x0 + colW + 12.0f;
                const float y0 = wp.y + 70.0f;
                const float H = (wp.y + ws.y - 10.0f) - y0;
                const float gap = 12.0f;

                const ImU32 cardBg = kCardBg;

                auto card = [&](float x, float y, float w, float h, const char* title)
                {
                    dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), cardBg, 4.0f);
                    dl->AddRect(ImVec2(x + 0.5f, y + 0.5f), ImVec2(x + w - 0.5f, y + h - 0.5f), IM_COL32(255, 255, 255, 20), 4.0f, 0, 1.0f);
                    dl->AddText(g_uiFont, 13.0f, ImVec2(x + 10.0f, y + 8.0f), IM_COL32(236, 236, 242, 255), title);
                };

                const bool isSettings = (s_sel == 3);
                const float themeH = 252.0f;
                const float setH = isSettings ? (H - themeH - gap) : H;
                const char* leftTitle = isSettings ? "Settings"
                    : (s_sel == 0 ? "Aim" : (s_sel == 1 ? "Visuals" : "World"));
                const char* rightTitle = isSettings ? "Configs"
                    : (s_sel == 0 ? "Aim" : (s_sel == 1 ? "Visuals" : "World"));
                card(cL, y0, colW, setH, leftTitle);
                card(cR, y0, colW, H, rightTitle);
                if (isSettings)
                    card(cL, y0 + setH + gap, colW, themeH, "Theme");

                static ImGuiKey kb = ImGuiKey_Delete;
                static bool kbCap = false;
                static int kbMode = 0;
                static bool kbMenu = false;
                static float kbAnim = 0.0f;
                static ImVec2 kbPos;
                static const char* kbModes[4] = { "Toggle", "Hold", "Always on", "Hold off" };
                static bool cb[3] = { true, false, false };
                static float an[3] = { 1.0f, 0.0f, 0.0f };
                {
                    float dtx = ImGui::GetIO().DeltaTime;
                    if (dtx <= 0.0f || dtx > 0.05f) dtx = 0.016f;
                    float kk = dtx * 14.0f;
                    if (kk > 1.0f) kk = 1.0f;
                    kbAnim += ((kbMenu ? 1.0f : 0.0f) - kbAnim) * kk;
                    float kc = dtx * 16.0f;
                    if (kc > 1.0f) kc = 1.0f;

                if (s_sel == 0)
                {
                    static float aimAnim = 0.0f;
                    static bool aimCap = false;

                    static const char* modeNames[4] = { "Toggle", "Hold", "Always on", "Hold off" };
                    static const char* methodNames[2] = { "Memory", "Mouse" };
                    static const char* aimMethodNames[2] = { "Memory", "Silent Aim" };
                    (void)methodNames;
                    static const char* hitboxNames[4] = { "Head", "Torso", "Left Leg", "Right Leg" };

                    float dtAim = ImGui::GetIO().DeltaTime;
                    if (dtAim <= 0.0f || dtAim > 0.05f) dtAim = 0.016f;
                    float ksAim = dtAim * 16.0f;
                    if (ksAim > 1.0f) ksAim = 1.0f;

                    const float rxA = cL + colW - 12.0f;
                    const float rxR = cR + colW - 12.0f;

                    {
                        const float yy = y0 + 46.0f;
                        const ImVec2 ka(rxA - 156.0f, yy - 1.0f), kb(rxA - 44.0f, yy + 19.0f);

                        ImGui::SetCursorScreenPos(ka);
                        ImGui::PushID(2600);
                        if (ImGui::InvisibleButton("##aimkey", ImVec2(kb.x - ka.x, 20.0f)))
                            aimCap = !aimCap;
                        if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
                            g_aimKeyMenuOpen = !g_aimKeyMenuOpen;
                        ImGui::PopID();

                        if (aimCap)
                        {
                            for (int k = ImGuiKey_Tab; k < ImGuiKey_NamedKey_END; ++k)
                            {
                                if (!ImGui::IsKeyPressed(static_cast<ImGuiKey>(k), false))
                                    continue;

                                g_aimKey = static_cast<ImGuiKey>(k);
                                g_aimKeyVk = imgui_key_to_vk(g_aimKey);
                                aimCap = false;
                                break;
                            }
                        }

                        ImGui::SetCursorScreenPos(ImVec2(rxA - 34.0f, yy - 1.0f));
                        ImGui::PushID(2601);
                        if (ImGui::InvisibleButton("##aimsw", ImVec2(34.0f, 18.0f)))
                            g_aimEnabled = !g_aimEnabled;
                        const bool aimHot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        aimAnim += ((g_aimEnabled ? 1.0f : 0.0f) - aimAnim) * ksAim;

                        dl->AddText(g_uiFont, 14.0f, ImVec2(cL + 12.0f, yy),
                            aimHot ? IM_COL32(255, 255, 255, 255) : kText, "Aim");
                        DrawKeycap(dl, ka, kb, aimCap ? "press a key"
                            : (g_aimKey == ImGuiKey_None ? "None" : ImGui::GetKeyName(g_aimKey)),
                            g_uiFont, 12.0f, aimCap);
                        DrawSwitch(dl, ImVec2(rxA - 34.0f, yy + 1.0f), aimAnim, aimHot, 34.0f, 18.0f);
                    }

                    auto dd_field = [&](int index, const char* label, const char* const* names, int value, int id, bool& open, bool& other)
                    {
                        const float yy = y0 + 46.0f + 34.0f * (float)index;
                        const ImVec2 f0(rxA - 170.0f, yy - 1.0f), f1(rxA, yy + 19.0f);

                        ImGui::SetCursorScreenPos(f0);
                        ImGui::PushID(id);
                        if (ImGui::InvisibleButton("##dd", ImVec2(170.0f, 20.0f)))
                        {
                            open = !open;
                            if (open) other = false;
                        }
                        const bool hot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        dl->AddRectFilled(f0, f1, hot ? IM_COL32(255, 255, 255, 18) : kField, 4.0f);
                        dl->AddRect(ImVec2(f0.x + 0.5f, f0.y + 0.5f), ImVec2(f1.x - 0.5f, f1.y - 0.5f),
                            open ? kPink : kLine, 4.0f);
                        dl->AddText(g_uiFont, 13.0f, ImVec2(f0.x + 8.0f, f0.y + 3.0f),
                            hot ? IM_COL32(255, 255, 255, 255) : kText, names[value]);
                        if (g_iconFont)
                            dl->AddText(g_iconFont, 10.0f, ImVec2(f1.x - 17.0f, f0.y + 5.0f), kDim, ICON_FA_CHEVRON_DOWN);

                        dl->AddText(g_uiFont, 14.0f, ImVec2(cL + 12.0f, yy), kText, label);
                    };

                    dd_field(1, "Method", aimMethodNames, g_aimMethod, 2610, g_aimMethodOpen, g_aimHitboxOpen);
                    dd_field(2, "Hitbox", hitboxNames, g_aimHitbox, 2620, g_aimHitboxOpen, g_aimMethodOpen);


                    {
                        const float yy = y0 + 46.0f + 34.0f * 3.0f;

                        ImGui::SetCursorScreenPos(ImVec2(rxA - 34.0f, yy - 1.0f));
                        ImGui::PushID(2625);
                        if (ImGui::InvisibleButton("##thick", ImVec2(34.0f, 18.0f)))
                            world::thick_on = !world::thick_on;
                        const bool hot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        static float thickAnim = 0.0f;
                        thickAnim += ((world::thick_on ? 1.0f : 0.0f) - thickAnim) * ksAim;

                        dl->AddText(g_uiFont, 14.0f, ImVec2(cL + 12.0f, yy),
                            hot ? IM_COL32(255, 255, 255, 255) : kText, "Thick Bullets");
                        DrawSwitch(dl, ImVec2(rxA - 34.0f, yy + 1.0f), thickAnim, hot, 34.0f, 18.0f);
                    }
                    auto dd_popup = [&](int index, const char* const* names, int count, int& value, int id, bool& open)
                    {
                        if (!open)
                            return;

                        const float yy = y0 + 46.0f + 34.0f * (float)index;
                        const ImVec2 f0(rxA - 170.0f, yy - 1.0f), f1(rxA, yy + 19.0f);
                        const ImVec2 m0(f0.x, f1.y + 2.0f), m1(f0.x + 170.0f, f1.y + 2.0f + 20.0f * (float)count + 6.0f);

                        dl->AddRectFilled(m0, m1, kPanelBg, 4.0f);
                        dl->AddRect(ImVec2(m0.x + 0.5f, m0.y + 0.5f), ImVec2(m1.x - 0.5f, m1.y - 0.5f), kLine, 4.0f);

                        bool anyHot = false;
                        for (int i = 0; i < count; ++i)
                        {
                            const ImVec2 i0(m0.x + 3.0f, m0.y + 3.0f + 20.0f * (float)i),
                                         i1(m1.x - 3.0f, i0.y + 20.0f);

                            ImGui::SetCursorScreenPos(i0);
                            ImGui::PushID(id * 10 + i);
                            const bool picked = ImGui::InvisibleButton("##ddi", ImVec2(i1.x - i0.x, 20.0f));
                            const bool ihot = ImGui::IsItemHovered();
                            ImGui::PopID();

                            if (ihot)
                            {
                                dl->AddRectFilled(i0, i1, kHover, 3.0f);
                                anyHot = true;
                            }

                            dl->AddText(g_uiFont, 13.0f, ImVec2(i0.x + 6.0f, i0.y + 3.0f),
                                (i == value) ? kPink : kText, names[i]);

                            if (picked)
                            {
                                value = i;
                                open = false;
                            }
                        }

                        const bool fieldHot = ImGui::IsMouseHoveringRect(f0, f1);
                        if (ImGui::IsMouseClicked(0) && !anyHot && !fieldHot)
                            open = false;
                    };

                    dd_popup(1, aimMethodNames, 2, g_aimMethod, 2610, g_aimMethodOpen);
                    dd_popup(2, hitboxNames, 4, g_aimHitbox, 2620, g_aimHitboxOpen);

                    if (g_aimKeyMenuOpen)
                    {
                        const float yy = y0 + 46.0f;
                        const ImVec2 m0(rxA - 156.0f, yy + 22.0f), m1(m0.x + 156.0f, m0.y + 4.0f * 20.0f + 6.0f);

                        dl->AddRectFilled(m0, m1, kPanelBg, 4.0f);
                        dl->AddRect(ImVec2(m0.x + 0.5f, m0.y + 0.5f), ImVec2(m1.x - 0.5f, m1.y - 0.5f), kLine, 4.0f);

                        bool anyHot = false;
                        for (int i = 0; i < 4; ++i)
                        {
                            const ImVec2 i0(m0.x + 3.0f, m0.y + 3.0f + 20.0f * (float)i),
                                         i1(m1.x - 3.0f, i0.y + 20.0f);

                            ImGui::SetCursorScreenPos(i0);
                            ImGui::PushID(2660 + i);
                            const bool picked = ImGui::InvisibleButton("##kmode", ImVec2(i1.x - i0.x, 20.0f));
                            const bool ihot = ImGui::IsItemHovered();
                            ImGui::PopID();

                            if (ihot)
                            {
                                dl->AddRectFilled(i0, i1, kHover, 3.0f);
                                anyHot = true;
                            }

                            dl->AddText(g_uiFont, 13.0f, ImVec2(i0.x + 6.0f, i0.y + 3.0f),
                                (i == g_aimKeyMode) ? kPink : kText, modeNames[i]);

                            if (picked)
                            {
                                g_aimKeyMode = i;
                                g_aimKeyMenuOpen = false;
                            }
                        }

                        const ImVec2 fk(rxA - 156.0f, y0 + 45.0f);
                        const bool keyFieldHot = ImGui::IsMouseHoveringRect(fk, ImVec2(fk.x + 156.0f, fk.y + 20.0f));
                        if (ImGui::IsMouseClicked(0) && !anyHot && !keyFieldHot)
                            g_aimKeyMenuOpen = false;
                    }

                    static float animS[8] = { -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f };
                    auto slider = [&](int index, float& y, const char* label, float& value, float lo, float hi, int id)
                    {
                        const float yy = y;
                        const float tx0 = cR + 150.0f, tx1 = rxR;

                        ImGui::SetCursorScreenPos(ImVec2(tx0, yy - 6.0f));
                        ImGui::PushID(id);
                        ImGui::InvisibleButton("##sl", ImVec2(tx1 - tx0, 26.0f));
                        if (ImGui::IsItemActive())
                        {
                            const float t = (ImGui::GetIO().MousePos.x - tx0) / (tx1 - tx0);
                            value = lo + std::clamp(t, 0.0f, 1.0f) * (hi - lo);
                        }
                        ImGui::PopID();

                        char val[16];
                        snprintf(val, sizeof(val), "%.0f", value);
                        dl->AddText(g_uiFont, 13.0f, ImVec2(cR + 112.0f, yy), kDim, val);
                        dl->AddText(g_uiFont, 14.0f, ImVec2(cR + 12.0f, yy), kText, label);

                        if (animS[index] < 0.0f)
                            animS[index] = value;
                        animS[index] += (value - animS[index]) * std::clamp(dtAim * 18.0f, 0.0f, 1.0f);

                        const float t = std::clamp((animS[index] - lo) / (hi - lo), 0.0f, 1.0f);
                        const ImVec2 s0(tx0, yy + 2.0f), s1(tx1, yy + 16.0f);

                        dl->AddRectFilled(s0, s1, kField, 4.0f);
                        dl->AddRect(ImVec2(s0.x + 0.5f, s0.y + 0.5f), ImVec2(s1.x - 0.5f, s1.y - 0.5f),
                            IM_COL32(255, 255, 255, 55), 4.0f);
                        if (t > 0.0f)
                            dl->AddRectFilled(ImVec2(s0.x + 2.0f, s0.y + 2.0f),
                                ImVec2(s0.x + 2.0f + (s1.x - s0.x - 4.0f) * t, s1.y - 2.0f), kPink, 3.0f);
                        y += 34.0f;
                    };

                    float ay = y0 + 46.0f;
                    slider(0, ay, "Smoothness", g_aimSmooth, 1.0f, 20.0f, 2630);
                    slider(1, ay, "FOV", g_aimFov, 20.0f, 500.0f, 2631);
                    slider(2, ay, "Thickness", world::thick_value, 0.1f, 8.0f, 2632);
                    slider(3, ay, "Silent FOV", g_silentFov, 20.0f, 1080.0f, 2636);
                    {
                        const float yy = ay;

                        ImGui::SetCursorScreenPos(ImVec2(rxR - 34.0f, yy - 1.0f));
                        ImGui::PushID(2635);
                        if (ImGui::InvisibleButton("##showfov", ImVec2(34.0f, 18.0f)))
                            g_aimShowFov = !g_aimShowFov;
                        const bool sfHot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        static float sfAnim = 0.0f;
                        sfAnim += ((g_aimShowFov ? 1.0f : 0.0f) - sfAnim) * ksAim;

                        dl->AddText(g_uiFont, 14.0f, ImVec2(cR + 12.0f, yy), kText, "Show FOV");
                        DrawSwitch(dl, ImVec2(rxR - 34.0f, yy + 1.0f), sfAnim, sfHot, 34.0f, 18.0f);
                    }

                    ay += 34.0f;
                    {
                        ImGui::SetCursorScreenPos(ImVec2(rxR - 34.0f, ay - 1.0f));
                        ImGui::PushID(2640);
                        if (ImGui::InvisibleButton("##sfov", ImVec2(34.0f, 18.0f)))
                            g_showSilentFov = !g_showSilentFov;
                        const bool hot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        static float anim = 0.0f;
                        anim += ((g_showSilentFov ? 1.0f : 0.0f) - anim) * ksAim;

                        dl->AddText(g_uiFont, 14.0f, ImVec2(cR + 12.0f, ay), kText, "Show Silent FOV");
                        DrawSwitch(dl, ImVec2(rxR - 34.0f, ay + 1.0f), anim, hot, 34.0f, 18.0f);
                        ay += 34.0f;
                    }
                    {
                        ImGui::SetCursorScreenPos(ImVec2(rxR - 34.0f, ay - 1.0f));
                        ImGui::PushID(2641);
                        if (ImGui::InvisibleButton("##tracer", ImVec2(34.0f, 18.0f)))
                            g_showTracer = !g_showTracer;
                        const bool hot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        static float anim = 0.0f;
                        anim += ((g_showTracer ? 1.0f : 0.0f) - anim) * ksAim;

                        dl->AddText(g_uiFont, 14.0f, ImVec2(cR + 12.0f, ay), kText, "Tracer");
                        DrawSwitch(dl, ImVec2(rxR - 34.0f, ay + 1.0f), anim, hot, 34.0f, 18.0f);
                    }
                }
                else if (s_sel == 1)
                {
                    float dtv = ImGui::GetIO().DeltaTime;
                    if (dtv <= 0.0f || dtv > 0.05f) dtv = 0.016f;
                    float kv = dtv * 16.0f;
                    if (kv > 1.0f) kv = 1.0f;

                    static const char* styleNames[2] = { "Full", "Corner" };
                    static const char* healthNames[2] = { "Gradient", "Solid" };

                    const float lx = cL + 4.0f;
                    const float rx = cL + colW - 12.0f;
                    const float ry = y0 + 34.0f;

                    auto swatch = [&](int index, float y, ImU32 col, int id)
                    {
                        const ImVec2 s0(rx - 34.0f - 26.0f, y), s1(s0.x + 18.0f, y + 18.0f);

                        ImGui::SetCursorScreenPos(s0);
                        ImGui::PushID(id);
                        ImGui::InvisibleButton("##sw", ImVec2(18.0f, 18.0f));
                        const bool hov = ImGui::IsItemHovered();
                        if (ImGui::IsItemClicked(0))
                        {
                            g_espTarget = index;
                            g_espAnchor = ImGui::GetIO().MousePos;
                            g_espOpen = true;
                        }
                        if (ImGui::IsItemClicked(1))
                        {
                            eCtxTarget = index;
                            eCtxPos = ImGui::GetIO().MousePos;
                            eCtxOpen = true;
                            eCtxFrame = ImGui::GetFrameCount();
                        }
                        ImGui::PopID();

                        dl->AddRectFilled(s0, s1, col, 4.0f);
                        dl->AddRect(ImVec2(s0.x + 0.5f, s0.y + 0.5f), ImVec2(s1.x - 0.5f, s1.y - 0.5f),
                            hov ? IM_COL32(255, 255, 255, 140) : kLine, 4.0f);
                    };

                    static float boxAnim = 0.0f;
                    {
                        const float cy = ry;
                        ImGui::SetCursorScreenPos(ImVec2(rx - 38.0f, cy - 2.0f));
                        ImGui::PushID(2300);
                        if (ImGui::InvisibleButton("##boxtog", ImVec2(42.0f, 22.0f)))
                            g_boxEsp = !g_boxEsp;
                        const bool hot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        boxAnim += ((g_boxEsp ? 1.0f : 0.0f) - boxAnim) * kv;

                        dl->AddText(g_uiFont, 14.0f, ImVec2(lx + 4.0f, cy + 1.0f),
                            hot ? IM_COL32(255, 255, 255, 255) : kText, "Box");
                        swatch(0, cy, g_espBoxColor, 2320);
                        DrawSwitch(dl, ImVec2(rx - 34.0f, cy), boxAnim, hot, 34.0f, 18.0f);
                    }

                    const float styleY = ry + 24.0f;

                    if (!g_boxEsp)
                        g_boxStyleOpen = false;
                    else
                    {
                        const ImVec2 f0(lx + 4.0f, styleY), f1(lx + 154.0f, styleY + 20.0f);

                        ImGui::SetCursorScreenPos(f0);
                        ImGui::PushID(2321);
                        if (ImGui::InvisibleButton("##style", ImVec2(150.0f, 20.0f)))
                        {
                            g_boxStyleOpen = !g_boxStyleOpen;
                            if (g_boxStyleOpen)
                                g_healthStyleOpen = false;
                        }
                        const bool fhot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        dl->AddRectFilled(f0, f1, fhot ? IM_COL32(255, 255, 255, 18) : kField, 4.0f);
                        dl->AddRect(ImVec2(f0.x + 0.5f, f0.y + 0.5f), ImVec2(f1.x - 0.5f, f1.y - 0.5f),
                            g_boxStyleOpen ? kPink : kLine, 4.0f);
                        dl->AddText(g_uiFont, 13.0f, ImVec2(f0.x + 8.0f, f0.y + 3.0f),
                            fhot ? IM_COL32(255, 255, 255, 255) : kText, styleNames[g_boxStyle]);
                        if (g_iconFont)
                            dl->AddText(g_iconFont, 10.0f, ImVec2(f1.x - 17.0f, f0.y + 5.0f), kDim, ICON_FA_CHEVRON_DOWN);
                    }

                    static float anims[3] = { 0.0f, 0.0f, 0.0f };
                    bool* flags[3] = { &g_espName, &g_espHealth, &g_espDistance };
                    const char* labels[3] = { "Name", "Health", "Distance" };
                    const ImU32 cols[3] = { g_espNameColor, g_espHealthColor, g_espDistanceColor };

                    const float rowsTop = ry + (g_boxEsp ? 52.0f : 22.0f);

                    for (int i = 0; i < 3; ++i)
                    {
                        const float cy = rowsTop + 22.0f * (float)i
                            + (g_espHealth && i >= 2 ? 28.0f : 0.0f);
                        const bool rowsBlocked = (g_boxEsp && g_boxStyleOpen) || (g_espHealth && g_healthStyleOpen);

                        bool chot = false;
                        if (!rowsBlocked)
                        {
                            ImGui::SetCursorScreenPos(ImVec2(rx - 38.0f, cy - 2.0f));
                            ImGui::PushID(2310 + i);
                            if (ImGui::InvisibleButton("##esptog", ImVec2(42.0f, 22.0f)))
                                *flags[i] = !*flags[i];
                            chot = ImGui::IsItemHovered();
                            ImGui::PopID();
                        }

                        anims[i] += ((*flags[i] ? 1.0f : 0.0f) - anims[i]) * kv;

                        dl->AddText(g_uiFont, 14.0f, ImVec2(lx + 4.0f, cy + 1.0f),
                            chot ? IM_COL32(255, 255, 255, 255) : kText, labels[i]);
                        swatch(i + 1, cy, cols[i], 2330 + i);
                        DrawSwitch(dl, ImVec2(rx - 34.0f, cy), anims[i], chot, 34.0f, 18.0f);
                    }

                    {
                        static const int kinds[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17 };
                        const float gx = cR + 12.0f;
                        const float grx = cR + colW - 12.0f;
                        const float gtop = y0 + 34.0f;
                        static float ranim[17] = { 0 };

                        for (int i = 0; i < 17; ++i)
                        {
                            const int k = kinds[i];
                            const float cy = gtop + 22.0f * (float)i;

                            ImGui::SetCursorScreenPos(ImVec2(grx - 38.0f, cy - 2.0f));
                            ImGui::PushID(2700 + i);
                            if (ImGui::InvisibleButton("##res", ImVec2(42.0f, 22.0f)))
                                g_resOn[k] = !g_resOn[k];
                            const bool rhot = ImGui::IsItemHovered();
                            ImGui::PopID();

                            const ImVec2 q0(gx + 2.0f, cy + 1.0f), q1(q0.x + 16.0f, q0.y + 16.0f);
                            ImGui::SetCursorScreenPos(q0);
                            ImGui::PushID(2900 + i);
                            ImGui::InvisibleButton("##rescol", ImVec2(16.0f, 16.0f));
                            const bool qhot = ImGui::IsItemHovered();
                            if (ImGui::IsItemClicked(0))
                            {
                                g_espTarget = 5 + k;
                                g_espAnchor = ImGui::GetIO().MousePos;
                                g_espOpen = true;
                            }
                            ImGui::PopID();

                            ranim[i] += ((g_resOn[k] ? 1.0f : 0.0f) - ranim[i]) * kv;

                            dl->AddRectFilled(q0, q1, g_resColor[k], 3.0f);
                            dl->AddRect(ImVec2(q0.x + 0.5f, q0.y + 0.5f), ImVec2(q1.x - 0.5f, q1.y - 0.5f),
                                qhot ? IM_COL32(255, 255, 255, 150) : kLine, 3.0f);

                            dl->AddText(g_uiFont, 14.0f, ImVec2(q1.x + 8.0f, cy + 1.0f),
                                rhot ? IM_COL32(255, 255, 255, 255) : kText, resources::name((resources::kind)k));
                            DrawSwitch(dl, ImVec2(grx - 34.0f, cy), ranim[i], rhot, 34.0f, 18.0f);
                        }
                    }

                    if (g_boxEsp && g_boxStyleOpen)
                    {
                        const ImVec2 f0(lx + 4.0f, styleY), f1(lx + 154.0f, styleY + 20.0f);
                        const ImVec2 m0(f0.x, f1.y + 2.0f), m1(f0.x + 150.0f, f1.y + 2.0f + 2.0f * 20.0f + 6.0f);

                        dl->AddRectFilled(m0, m1, kPanelBg, 4.0f);
                        dl->AddRect(ImVec2(m0.x + 0.5f, m0.y + 0.5f), ImVec2(m1.x - 0.5f, m1.y - 0.5f), kLine, 4.0f);

                        bool anyHot = false;
                        for (int k = 0; k < 2; ++k)
                        {
                            const ImVec2 i0(m0.x + 3.0f, m0.y + 3.0f + 20.0f * (float)k),
                                         i1(m1.x - 3.0f, i0.y + 20.0f);

                            ImGui::SetCursorScreenPos(i0);
                            ImGui::PushID(2340 + k);
                            const bool picked = ImGui::InvisibleButton("##styleItem", ImVec2(i1.x - i0.x, 20.0f));
                            const bool ihot = ImGui::IsItemHovered();
                            ImGui::PopID();

                            if (ihot)
                            {
                                dl->AddRectFilled(i0, i1, kHover, 3.0f);
                                anyHot = true;
                            }

                            dl->AddText(g_uiFont, 13.0f, ImVec2(i0.x + 6.0f, i0.y + 3.0f),
                                (k == g_boxStyle) ? kPink : kText, styleNames[k]);

                            if (picked)
                            {
                                g_boxStyle = k;
                                g_boxStyleOpen = false;
                            }
                        }

                        const bool fieldHot = ImGui::IsMouseHoveringRect(f0, ImVec2(f0.x + 150.0f, f0.y + 20.0f));
                        if (ImGui::IsMouseClicked(0) && !anyHot && !fieldHot)
                            g_boxStyleOpen = false;
                    }

                    const float healthY = rowsTop + 2.0f * 22.0f;

                    if (!g_espHealth)
                        g_healthStyleOpen = false;
                    else
                    {
                        const ImVec2 h0(lx + 4.0f, healthY), h1(lx + 154.0f, healthY + 20.0f);

                        ImGui::SetCursorScreenPos(h0);
                        ImGui::PushID(2350);
                        if (ImGui::InvisibleButton("##hstyle", ImVec2(150.0f, 20.0f)))
                        {
                            g_healthStyleOpen = !g_healthStyleOpen;
                            if (g_healthStyleOpen)
                                g_boxStyleOpen = false;
                        }
                        const bool hhot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        dl->AddRectFilled(h0, h1, hhot ? IM_COL32(255, 255, 255, 18) : kField, 4.0f);
                        dl->AddRect(ImVec2(h0.x + 0.5f, h0.y + 0.5f), ImVec2(h1.x - 0.5f, h1.y - 0.5f),
                            g_healthStyleOpen ? kPink : kLine, 4.0f);
                        dl->AddText(g_uiFont, 13.0f, ImVec2(h0.x + 8.0f, h0.y + 3.0f),
                            hhot ? IM_COL32(255, 255, 255, 255) : kText, healthNames[g_healthStyle]);
                        if (g_iconFont)
                            dl->AddText(g_iconFont, 10.0f, ImVec2(h1.x - 17.0f, h0.y + 5.0f), kDim, ICON_FA_CHEVRON_DOWN);

                        if (g_healthStyleOpen)
                        {
                            const ImVec2 m0(h0.x, h1.y + 2.0f), m1(h0.x + 150.0f, h1.y + 2.0f + 2.0f * 20.0f + 6.0f);
                            dl->AddRectFilled(m0, m1, kPanelBg, 4.0f);
                            dl->AddRect(ImVec2(m0.x + 0.5f, m0.y + 0.5f), ImVec2(m1.x - 0.5f, m1.y - 0.5f), kLine, 4.0f);

                            bool anyHotH = false;
                            for (int k = 0; k < 2; ++k)
                            {
                                const ImVec2 i0(m0.x + 3.0f, m0.y + 3.0f + 20.0f * (float)k),
                                             i1(m1.x - 3.0f, i0.y + 20.0f);

                                ImGui::SetCursorScreenPos(i0);
                                ImGui::PushID(2360 + k);
                                const bool picked = ImGui::InvisibleButton("##healthItem", ImVec2(i1.x - i0.x, 20.0f));
                                const bool ihot = ImGui::IsItemHovered();
                                ImGui::PopID();

                                if (ihot)
                                {
                                    dl->AddRectFilled(i0, i1, kHover, 3.0f);
                                    anyHotH = true;
                                }

                                dl->AddText(g_uiFont, 13.0f, ImVec2(i0.x + 6.0f, i0.y + 3.0f),
                                    (k == g_healthStyle) ? kPink : kText, healthNames[k]);

                                if (picked)
                                {
                                    g_healthStyle = k;
                                    g_healthStyleOpen = false;
                                }
                            }

                            const bool fieldHotH = ImGui::IsMouseHoveringRect(h0, ImVec2(h0.x + 150.0f, h0.y + 20.0f));
                            if (ImGui::IsMouseClicked(0) && !anyHotH && !fieldHotH)
                                g_healthStyleOpen = false;
                        }
                    }

                    if (g_espOpen && g_espTarget >= 0 && g_espTarget < g_espSlots)
                    {
                        const ImVec2 p0(g_espAnchor.x - 150.0f, g_espAnchor.y + 26.0f), p1(p0.x + 170.0f, p0.y + 142.0f);
                        const ImVec2 a(p0.x + 8.0f, p0.y + 8.0f), b(p1.x - 8.0f, p0.y + 94.0f);
                        const ImVec2 h0(a.x, p0.y + 102.0f), h1(b.x, p0.y + 114.0f);
                        const ImVec2 t0(a.x, p0.y + 122.0f), t1(b.x, p0.y + 134.0f);

                        if (p0.y > wp.y) { ImGui::SetCursorScreenPos(ImVec2(wp.x, wp.y)); if (ImGui::InvisibleButton("##bdT", ImVec2(ws.x, p0.y - wp.y))) g_espOpen = false; }
                        if (p1.y < wp.y + ws.y) { ImGui::SetCursorScreenPos(ImVec2(wp.x, p1.y)); if (ImGui::InvisibleButton("##bdB", ImVec2(ws.x, wp.y + ws.y - p1.y))) g_espOpen = false; }
                        if (p0.x > wp.x) { ImGui::SetCursorScreenPos(ImVec2(wp.x, p0.y)); if (ImGui::InvisibleButton("##bdL", ImVec2(p0.x - wp.x, p1.y - p0.y))) g_espOpen = false; }
                        if (p1.x < wp.x + ws.x) { ImGui::SetCursorScreenPos(ImVec2(p1.x, p0.y)); if (ImGui::InvisibleButton("##bdR", ImVec2(wp.x + ws.x - p1.x, p1.y - p0.y))) g_espOpen = false; }

                        dl->AddRectFilled(p0, p1, kPanelBg, 6.0f);
                        dl->AddRect(p0, p1, kLine, 6.0f);
                        dl->AddRectFilledMultiColor(a, b, IM_COL32_WHITE, HueOf(eh), IM_COL32_BLACK, IM_COL32_BLACK);
                        DrawHue(dl, h0, h1);
                        DrawChecker(dl, t0, t1);

                        float rr = 0.0f, gg = 0.0f, bb = 0.0f;
                        ImGui::ColorConvertHSVtoRGB(eh, es, ev, rr, gg, bb);
                        const ImU32 cc = IM_COL32((int)(rr * 255.0f), (int)(gg * 255.0f), (int)(bb * 255.0f), 255);
                        *g_espCols[g_espTarget] = (cc & 0x00FFFFFFu) | (*g_espCols[g_espTarget] & 0xFF000000u);

                        dl->AddRectFilledMultiColor(t0, t1, cc, IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), cc);
                        RoundCorners(dl, h0, h1, 3.0f, IM_COL32(20, 20, 22, 255));
                        RoundCorners(dl, t0, t1, 3.0f, IM_COL32(20, 20, 22, 255));

                        const ImVec2 sv(a.x + (b.x - a.x) * es, a.y + (b.y - a.y) * (1.0f - ev));
                        dl->AddCircleFilled(sv, 6.0f, cc);
                        dl->AddCircle(sv, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);
                        const ImVec2 hc(h0.x + (h1.x - h0.x) * eh, (h0.y + h1.y) * 0.5f);
                        dl->AddCircleFilled(hc, 6.0f, HueOf(eh));
                        dl->AddCircle(hc, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);
                        const ImVec2 ac(t0.x + (t1.x - t0.x) * ealpha, (t0.y + t1.y) * 0.5f);
                        dl->AddCircleFilled(ac, 6.0f, Fade(cc, ealpha));
                        dl->AddCircle(ac, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);

                        ImGui::SetCursorScreenPos(a);
                        ImGui::PushID(2400);
                        ImGui::InvisibleButton("##sv", ImVec2(b.x - a.x, b.y - a.y));
                        if (ImGui::IsItemActive())
                        {
                            es = std::clamp((ImGui::GetIO().MousePos.x - a.x) / (b.x - a.x), 0.0f, 1.0f);
                            ev = std::clamp(1.0f - (ImGui::GetIO().MousePos.y - a.y) / (b.y - a.y), 0.0f, 1.0f);
                        }
                        ImGui::PopID();

                        ImGui::SetCursorScreenPos(h0);
                        ImGui::PushID(2401);
                        ImGui::InvisibleButton("##hue", ImVec2(h1.x - h0.x, h1.y - h0.y));
                        if (ImGui::IsItemActive())
                            eh = std::clamp((ImGui::GetIO().MousePos.x - h0.x) / (h1.x - h0.x), 0.0f, 0.999f);
                        ImGui::PopID();

                        ImGui::SetCursorScreenPos(t0);
                        ImGui::PushID(2402);
                        ImGui::InvisibleButton("##alpha", ImVec2(t1.x - t0.x, t1.y - t0.y));
                        if (ImGui::IsItemActive())
                            ealpha = std::clamp((ImGui::GetIO().MousePos.x - t0.x) / (t1.x - t0.x), 0.0f, 1.0f);
                        ImGui::PopID();
                    }
                }
                else if (s_sel == 2)
                {
                    float dtW = ImGui::GetIO().DeltaTime;
                    if (dtW <= 0.0f || dtW > 0.05f) dtW = 0.016f;
                    const float kW = std::clamp(dtW * 16.0f, 0.0f, 1.0f);

                    const float rxA = cL + colW - 12.0f;
                    const float tx0 = cL + 12.0f;

                    static float wAnim[2] = { 0.0f, 0.0f };
                    static float wSlide[2] = { -1.0f, -1.0f };

                    auto wRow = [&](int index, float& y, const char* label, bool& on, float& value, float lo, float hi, int id, const char* fmt)
                    {
                        const float yy = y;
                        const float tx1 = rxA;

                        char val[16];
                        snprintf(val, sizeof(val), fmt, value);
                        const ImVec2 vs = g_uiFont->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, val);

                        ImGui::SetCursorScreenPos(ImVec2(rxA - 34.0f, yy - 1.0f));
                        ImGui::PushID(id);
                        if (ImGui::InvisibleButton("##wrow", ImVec2(34.0f, 18.0f)))
                            on = !on;
                        const bool hot = ImGui::IsItemHovered();
                        ImGui::PopID();

                        if (on)
                        {
                            ImGui::SetCursorScreenPos(ImVec2(tx0, yy + 20.0f));
                            ImGui::PushID(id + 100);
                            ImGui::InvisibleButton("##wbar", ImVec2(tx1 - tx0, 20.0f));
                            if (ImGui::IsItemActive())
                            {
                                const float t = (ImGui::GetIO().MousePos.x - tx0) / (tx1 - tx0);
                                value = lo + std::clamp(t, 0.0f, 1.0f) * (hi - lo);
                            }
                            ImGui::PopID();
                        }

                        wAnim[index] += ((on ? 1.0f : 0.0f) - wAnim[index]) * kW;

                        dl->AddText(g_uiFont, 14.0f, ImVec2(tx0, yy),
                            hot ? IM_COL32(255, 255, 255, 255) : kText, label);
                        DrawSwitch(dl, ImVec2(rxA - 34.0f, yy + 1.0f), wAnim[index], hot, 34.0f, 18.0f);

                        if (!on)
                        {
                            y += 30.0f;
                            return;
                        }
                        y += 46.0f;

                        dl->AddText(g_uiFont, 13.0f, ImVec2(rxA - 42.0f - vs.x, yy + 1.0f), kDim, val);

                        if (wSlide[index] < 0.0f)
                            wSlide[index] = value;
                        wSlide[index] += (value - wSlide[index]) * std::clamp(dtW * 18.0f, 0.0f, 1.0f);

                        const float t = std::clamp((wSlide[index] - lo) / (hi - lo), 0.0f, 1.0f);
                        const ImVec2 s0(tx0, yy + 22.0f), s1(tx1, yy + 32.0f);

                        dl->AddRectFilled(s0, s1, kField, 4.0f);
                        dl->AddRect(ImVec2(s0.x + 0.5f, s0.y + 0.5f), ImVec2(s1.x - 0.5f, s1.y - 0.5f),
                            IM_COL32(255, 255, 255, 55), 4.0f);
                        if (t > 0.0f)
                            dl->AddRectFilled(ImVec2(s0.x + 2.0f, s0.y + 2.0f),
                                ImVec2(s0.x + 2.0f + (s1.x - s0.x - 4.0f) * t, s1.y - 2.0f), kPink, 3.0f);
                    };

                    float wy = y0 + 46.0f;
                    wRow(0, wy, "Time Changer", world::time_on, world::hour, 0.0f, 24.0f, 2800, "%.1f h");
                    wRow(1, wy, "Field of View", world::fov_on, world::fov, 40.0f, 140.0f, 2801, "%.0f");


                }
                else if (s_sel == 3)
                {

                    static const char* sLabels[5] = { "Vsync", "FPS overlay", "Notifications", "Auto-save", "Stream-proof" };

                    float dtg = ImGui::GetIO().DeltaTime;
                    if (dtg <= 0.0f || dtg > 0.05f) dtg = 0.016f;
                    float kg = dtg * 16.0f;
                    if (kg > 1.0f) kg = 1.0f;

                    const float rx = cL + colW - 12.0f;
                    for (int i = 0; i < 5; ++i)
                    {
                        const float yy = y0 + 46.0f + 34.0f * (float)i;

                        if (i == 1)
                        {
                            const float tx0 = cL + 150.0f, tx1 = rx;
                            ImGui::SetCursorScreenPos(ImVec2(tx0, yy - 6.0f));
                            ImGui::PushID(900 + i);
                            ImGui::InvisibleButton("##fps", ImVec2(tx1 - tx0, 26.0f));
                            if (ImGui::IsItemActive())
                            {
                                g_fps = ((ImGui::GetIO().MousePos.x - tx0) / (tx1 - tx0)) * 240.0f;
                                if (g_fps < 30.0f) g_fps = 30.0f;
                                if (g_fps > 240.0f) g_fps = 240.0f;
                            }
                            ImGui::PopID();
                            g_fpsA += (g_fps - g_fpsA) * (dtg * 18.0f);
                            const float t = g_fpsA / 240.0f;
                            dl->AddText(g_uiFont, 14.0f, ImVec2(cL + 12.0f, yy), kText, sLabels[i]);

                            static bool g_fpsEdit = false;
                            static char g_fpsBuf[8] = "";
                            const float vx = cL + 112.0f;
                            if (!g_fpsEdit)
                            {
                                char fb[8];
                                snprintf(fb, sizeof(fb), "%d", (int)(g_fps + 0.5f));
                                dl->AddText(g_uiFont, 13.0f, ImVec2(vx + 4.0f, yy), kDim, fb);
                                ImGui::SetCursorScreenPos(ImVec2(vx, yy - 3.0f));
                                ImGui::PushID(960);
                                if (ImGui::InvisibleButton("##fv", ImVec2(46.0f, 20.0f)))
                                {
                                    snprintf(g_fpsBuf, sizeof(g_fpsBuf), "%d", (int)(g_fps + 0.5f));
                                    g_fpsEdit = true;
                                }
                                ImGui::PopID();
                            }
                            else
                            {
                                ImGui::PushID(961);
                                dl->AddRectFilled(ImVec2(vx - 4.0f, yy - 3.0f), ImVec2(vx + 52.0f, yy + 17.0f), kField, 4.0f);
                                dl->AddRect(ImVec2(vx - 3.5f, yy - 2.5f), ImVec2(vx + 51.5f, yy + 16.5f), kPink, 4.0f);
                                ImGui::SetCursorScreenPos(ImVec2(vx + 2.0f, yy + 1.0f));
                                ImGui::SetNextItemWidth(46.0f);
                                ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0));
                                ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(238 / 255.0f, 238 / 255.0f, 243 / 255.0f, 1.0f));
                                ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, ImVec4(255 / 255.0f, 139 / 255.0f, 179 / 255.0f, 0.35f));
                                ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
                                ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
                                if (!ImGui::IsAnyItemActive())
                                    ImGui::SetKeyboardFocusHere();
                                const bool done = ImGui::InputText("##fpsIn", g_fpsBuf, sizeof(g_fpsBuf), ImGuiInputTextFlags_CharsDecimal | ImGuiInputTextFlags_EnterReturnsTrue);
                                const bool left = ImGui::IsItemDeactivated();
                                ImGui::PopStyleVar(2);
                                ImGui::PopStyleColor(3);
                                if (done || left)
                                {
                                    float v = (float)atof(g_fpsBuf);
                                    if (v < 30.0f) v = 30.0f;
                                    if (v > 240.0f) v = 240.0f;
                                    g_fps = v;
                                    g_fpsA = v;
                                    g_fpsEdit = false;
                                }
                                ImGui::PopID();
                            }

                            const ImVec2 s0(tx0, yy + 2.0f), s1(tx1, yy + 16.0f);
                            dl->AddRectFilled(s0, s1, kField, 4.0f);
                            dl->AddRect(ImVec2(s0.x + 0.5f, s0.y + 0.5f), ImVec2(s1.x - 0.5f, s1.y - 0.5f), IM_COL32(255, 255, 255, 55), 4.0f);
                            if (t > 0.0f)
                                dl->AddRectFilled(ImVec2(s0.x + 2.0f, s0.y + 2.0f), ImVec2(s0.x + 2.0f + (s1.x - s0.x - 4.0f) * t, s1.y - 2.0f), kPink, 3.0f);

                            continue;
                        }

                        bool* vals[4] = { &g_vs, &g_notif, &g_auto, &g_sp };
                        const int si = (i == 0) ? 0 : (i - 1);
                        ImGui::SetCursorScreenPos(ImVec2(rx - 34.0f, yy - 1.0f));
                        ImGui::PushID(900 + i);
                        if (ImGui::InvisibleButton("##sw", ImVec2(34.0f, 18.0f)))
                            *vals[si] = !*vals[si];
                        const bool hot = ImGui::IsItemHovered();
                        ImGui::PopID();
                        gA[si] += ((*vals[si] ? 1.0f : 0.0f) - gA[si]) * kg;
                        dl->AddText(g_uiFont, 14.0f, ImVec2(cL + 12.0f, yy), hot ? IM_COL32(255, 255, 255, 255) : kText, sLabels[i]);
                        DrawSwitch(dl, ImVec2(rx - 34.0f, yy + 1.0f), gA[si], hot, 34.0f, 18.0f);
                    }

                    {
                        static const char* thNames[7] = { "Accent", "Card", "Panel", "Text", "Outline", "Hover", "Track" };
                        const float rx2 = cL + colW - 12.0f;
                        const float gy = y0 + setH + gap + 32.0f;
                        for (int i = 0; i < 7; ++i)
                        {
                            const float ty = gy + 30.0f * (float)i;
                            const ImVec2 sw(rx2 - 30.0f, ty - 1.0f), se(sw.x + 20.0f, sw.y + 20.0f);
                            ImGui::SetCursorScreenPos(sw);
                            ImGui::PushID(600 + i);
                            if (ImGui::InvisibleButton("##thsw", ImVec2(20.0f, 20.0f)))
                            {
                                const bool same = (cOpen && cTarget == i);
                                cTarget = i;
                                cOpen = !same;
                                cAnchor = sw;

                                if (sw.y + 26.0f + 142.0f > wp.y + ws.y)
                                    cAnchor.y = sw.y - 152.0f;
                                ImGui::ColorConvertRGBtoHSV(
                                    ((*thCols[i] >> IM_COL32_R_SHIFT) & 0xFF) / 255.0f,
                                    ((*thCols[i] >> IM_COL32_G_SHIFT) & 0xFF) / 255.0f,
                                    ((*thCols[i] >> IM_COL32_B_SHIFT) & 0xFF) / 255.0f, ch, cs, cv);
                            }
                            const bool hot = ImGui::IsItemHovered();
                            if (ImGui::IsItemClicked(ImGuiMouseButton_Right))
                            {
                                ctxOpen = true;
                                ctxTarget = i;
                                ctxPos = io.MousePos;
                                ctxFrame = ImGui::GetFrameCount();
                            }
                            ImGui::PopID();
                            dl->AddRectFilled(sw, se, *thCols[i], 4.0f);
                            dl->AddRect(ImVec2(sw.x + 0.5f, sw.y + 0.5f), ImVec2(se.x - 0.5f, se.y - 0.5f), kLine, 4.0f);
                            dl->AddText(g_uiFont, 14.0f, ImVec2(cL + 12.0f, ty), hot ? IM_COL32(255, 255, 255, 255) : kText, thNames[i]);
                        }
                    }

                    {
                        auto loadCfg = [](const std::string& n)
                        {
                            std::ifstream f(cfgDir + "\\" + n + ".ini");
                            if (!f) return;
                            std::string k;
                            while (f >> k)
                            {
                                if (k == "keybind") { int v; f >> v; ms[0] = v != 0; }
                                else if (k == "watermark") { int v; f >> v; ms[1] = v != 0; }
                                else if (k == "vsync") { int v; f >> v; g_vs = v != 0; }
                                else if (k == "notifications") { int v; f >> v; g_notif = v != 0; }
                                else if (k == "autosave") { int v; f >> v; g_auto = v != 0; }
                                else if (k == "streamproof") { int v; f >> v; g_sp = v != 0; }
                                else if (k == "fps")
                                {
                                    float v; f >> v;
                                    if (v < 30.0f) v = 30.0f;
                                    if (v > 240.0f) v = 240.0f;
                                    g_fps = v; g_fpsA = v;
                                }
                                else if (k == "esp_box") { int v; f >> v; g_boxEsp = v != 0; }
                                else if (k == "esp_name") { int v; f >> v; g_espName = v != 0; }
                                else if (k == "esp_health") { int v; f >> v; g_espHealth = v != 0; }
                                else if (k == "esp_distance") { int v; f >> v; g_espDistance = v != 0; }
                                else if (k == "box_style")
                                {
                                    int v; f >> v;
                                    g_boxStyle = (v == 1) ? 1 : 0;
                                }
                                else if (k == "health_style")
                                {
                                    int v; f >> v;
                                    g_healthStyle = (v == 1) ? 1 : 0;
                                }
                                else if (k == "freecam") { int v; f >> v; }
                                else if (k == "freecam_key")
                                {
                                    int v; f >> v;
                                    g_freecamKeyVk = v;
                                    g_freecamKey = vk_to_imgui_key(v);
                                }
                                else if (k == "freecam_speed")
                                {
                                    int v; f >> v;
                                    if (v < 5) v = 5;
                                    if (v > 500) v = 500;
                                }
                                else if (k == "aim") { int v; f >> v; }
                                else if (k == "aim_key")
                                {
                                    int v; f >> v;
                                    g_aimKeyVk = v;
                                    g_aimKey = vk_to_imgui_key(v);
                                }
                                else if (k == "aim_method") { int v; f >> v; g_aimMethod = (v == 1) ? 1 : 0; }
                                else if (k == "aim_hitbox") { int v; f >> v; g_aimHitbox = (v >= 0 && v <= 3) ? v : 0; }
                                else if (k == "aim_smooth")
                                {
                                    int v; f >> v;
                                    g_aimSmooth = (float)std::clamp(v, 1, 20);
                                }
                                else if (k == "aim_fov")
                                {
                                    int v; f >> v;
                                    g_aimFov = (float)std::clamp(v, 20, 500);
                                }
                                else if (k == "aim_showfov") { int v; f >> v; g_aimShowFov = v != 0; }
                                else if (k == "aim_mode")
                                {
                                    int v; f >> v;
                                    g_aimKeyMode = (v >= 0 && v <= 3) ? v : 1;
                                }
                                else if (k == "esp_box_col") { int v; f >> v; g_espBoxColor = IM_COL32((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF, 255); }
                                else if (k == "esp_name_col") { int v; f >> v; g_espNameColor = IM_COL32((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF, 255); }
                                else if (k == "esp_dist_col") { int v; f >> v; g_espDistanceColor = IM_COL32((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF, 255); }
                                else if (k == "esp_hp_col") { int v; f >> v; g_espHealthColor = IM_COL32((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF, 255); }
                                else { std::string skip; std::getline(f, skip); }
                            }
                        };

                        if (cfgRefresh)
                        {
                            cfgRefresh = false;
                            cfgList.clear();
                            std::error_code ec;
                            std::filesystem::create_directories(cfgDir, ec);
                            for (auto& e : std::filesystem::directory_iterator(cfgDir, ec))
                            {
                                if (!e.is_regular_file(ec)) continue;
                                auto p = e.path();
                                if (p.extension() != ".ini") continue;
                                cfgList.push_back(p.stem().string());
                            }
                            std::sort(cfgList.begin(), cfgList.end());
                            if (!cfgSel.empty())
                            {
                                bool there = false;
                                for (auto& n : cfgList) if (n == cfgSel) { there = true; break; }
                                if (!there) cfgSel.clear();
                            }
                        }

                        auto lower = [](std::string s) { for (auto& c : s) c = (char)std::tolower((unsigned char)c); return s; };
                        const std::string sl = lower(std::string(cfgSearch));
                        std::vector<std::string> view;
                        for (auto& n : cfgList)
                            if (sl.empty() || lower(n).find(sl) != std::string::npos)
                                view.push_back(n);

                        const float cx0 = cR + 12.0f, cw = colW - 24.0f;
                        const float fh = 20.0f, bh = 22.0f, bgap = 6.0f;
                        const float top = y0 + 46.0f;
                        const float listTop = top + fh + 8.0f;
                        const float btnStack = 4.0f * bh + 3.0f * bgap;
                        const float nameTop = (y0 + H - 12.0f) - btnStack - 8.0f - fh;
                        const float listH = nameTop - 8.0f - listTop;
                        const float btnTop = nameTop + fh + 8.0f;

                        auto field = [&](float x, float y, float w, float h)
                        {
                            dl->AddRectFilled(ImVec2(x, y), ImVec2(x + w, y + h), kField, 4.0f);
                            dl->AddRect(ImVec2(x + 0.5f, y + 0.5f), ImVec2(x + w - 0.5f, y + h - 0.5f), kLine, 4.0f);
                        };

                        field(cx0, top, cw, fh);
                        ImGui::SetCursorScreenPos(ImVec2(cx0 + 6.0f, top + 2.0f));
                        ImGui::PushID(1200);
                        ImGui::SetNextItemWidth(cw - 12.0f);
                        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(238 / 255.0f, 238 / 255.0f, 243 / 255.0f, 1.0f));
                        ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, ImVec4(255 / 255.0f, 139 / 255.0f, 179 / 255.0f, 0.35f));
                        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
                        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
                        ImGui::InputTextWithHint("##cfgSearch", "Search..", cfgSearch, sizeof(cfgSearch));
                        ImGui::PopStyleVar(2);
                        ImGui::PopStyleColor(5);
                        ImGui::PopID();

                        ImGui::SetCursorScreenPos(ImVec2(cx0, listTop));
                        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleColor(ImGuiCol_ScrollbarBg, ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleVar(ImGuiStyleVar_ScrollbarSize, 6.0f);
                        ImGui::BeginChild("##cfgList", ImVec2(cw, listH), false, ImGuiWindowFlags_NoBackground);
                        const float scY = ImGui::GetScrollY();
                        for (size_t i = 0; i < view.size(); ++i)
                        {
                            const std::string& nm = view[i];
                            const bool on = (nm == cfgSel);
                            const float ry = listTop + 4.0f + 22.0f * (float)i - scY;
                            ImGui::PushID((int)i + 1300);
                            ImGui::SetCursorScreenPos(ImVec2(cx0 + 4.0f, ry));
                            ImGui::InvisibleButton("##cfg", ImVec2(cw - 8.0f, 22.0f));
                            const bool chot = ImGui::IsItemHovered();
                            if (ImGui::IsItemClicked()) cfgSel = nm;
                            ImGui::PopID();
                            if (chot && !on)
                                dl->AddRectFilled(ImVec2(cx0 + 4.0f, ry), ImVec2(cx0 + cw - 4.0f, ry + 22.0f), kHover, 3.0f);
                            dl->AddText(g_uiFont, 13.0f, ImVec2(cx0 + 12.0f, ry + 4.0f), (on || chot) ? kPink : kText, nm.c_str());
                        }
                        ImGui::EndChild();
                        ImGui::PopStyleVar();
                        ImGui::PopStyleColor(2);
                        dl->AddRect(ImVec2(cx0 + 0.5f, listTop + 0.5f), ImVec2(cx0 + cw - 0.5f, listTop + listH - 0.5f), kLine, 4.0f);

                        field(cx0, nameTop, cw, fh);
                        ImGui::SetCursorScreenPos(ImVec2(cx0 + 6.0f, nameTop + 2.0f));
                        ImGui::PushID(1201);
                        ImGui::SetNextItemWidth(cw - 12.0f);
                        ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleColor(ImGuiCol_FrameBgHovered, ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleColor(ImGuiCol_FrameBgActive, ImVec4(0, 0, 0, 0));
                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(238 / 255.0f, 238 / 255.0f, 243 / 255.0f, 1.0f));
                        ImGui::PushStyleColor(ImGuiCol_TextSelectedBg, ImVec4(255 / 255.0f, 139 / 255.0f, 179 / 255.0f, 0.35f));
                        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f));
                        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 0.0f);
                        ImGui::InputTextWithHint("##cfgName", "Config name", cfgName, sizeof(cfgName));
                        ImGui::PopStyleVar(2);
                        ImGui::PopStyleColor(5);
                        ImGui::PopID();

                        static const char* cfgBtns[4] = { "Create", "Delete", "Load", "Save" };
                        for (int b = 0; b < 4; ++b)
                        {
                            const float by = btnTop + (bh + bgap) * (float)b;
                            ImGui::SetCursorScreenPos(ImVec2(cx0, by));
                            ImGui::PushID(1250 + b);
                            const bool bclicked = ImGui::InvisibleButton("##cfgbtn", ImVec2(cw, bh));
                            const bool bhot = ImGui::IsItemHovered();
                            ImGui::PopID();
                            dl->AddRectFilled(ImVec2(cx0, by), ImVec2(cx0 + cw, by + bh), bhot ? IM_COL32(255, 255, 255, 30) : kField, 4.0f);
                            dl->AddRect(ImVec2(cx0 + 0.5f, by + 0.5f), ImVec2(cx0 + cw - 0.5f, by + bh - 0.5f), kLine, 4.0f);
                            const ImVec2 ts = g_uiFont->CalcTextSizeA(13.0f, FLT_MAX, 0.0f, cfgBtns[b]);
                            dl->AddText(g_uiFont, 13.0f, ImVec2(cx0 + (cw - ts.x) * 0.5f, by + (bh - ts.y) * 0.5f), bhot ? kPink : kText, cfgBtns[b]);
                            if (!bclicked) continue;

                            const std::string clean = cfgClean(cfgName);
                            const int cn = (int)clean.size();
                            if (b == 0)
                            {
                                if (cn > 0) { saveCfg(clean); cfgSel = clean; cfgName[0] = '\0'; cfgRefresh = true; }
                            }
                            else if (b == 1)
                            {
                                if (!cfgSel.empty())
                                {
                                    std::error_code ec;
                                    std::filesystem::remove(cfgDir + "\\" + cfgSel + ".ini", ec);
                                    cfgSel.clear();
                                    cfgRefresh = true;
                                }
                            }
                            else if (b == 2)
                            {
                                if (!cfgSel.empty()) loadCfg(cfgSel);
                            }
                            else
                            {
                                if (!cfgSel.empty()) saveCfg(cfgSel);
                                else if (cn > 0) { saveCfg(clean); cfgSel = clean; cfgName[0] = '\0'; cfgRefresh = true; }
                            }
                        }
                    }
                }
                }

                g_vsync = g_vs;
                g_streamProof = g_sp;
                g_fpsCap = (int)(g_fps + 0.5f);

                if (cOpen)
                {
                    const ImVec2 p0(cAnchor.x - 150.0f, cAnchor.y + 26.0f), p1(p0.x + 170.0f, p0.y + 142.0f);
                    const ImVec2 a(p0.x + 8.0f, p0.y + 8.0f), b(p1.x - 8.0f, p0.y + 94.0f);
                    const ImVec2 h0(a.x, p0.y + 102.0f), h1(b.x, p0.y + 114.0f);
                    const ImVec2 t0(a.x, p0.y + 122.0f), t1(b.x, p0.y + 134.0f);

                    if (p0.y > wp.y)
                    {
                        ImGui::SetCursorScreenPos(ImVec2(wp.x, wp.y));
                        if (ImGui::InvisibleButton("##bdT", ImVec2(ws.x, p0.y - wp.y)))
                            cOpen = false;
                    }
                    if (p1.y < wp.y + ws.y)
                    {
                        ImGui::SetCursorScreenPos(ImVec2(wp.x, p1.y));
                        if (ImGui::InvisibleButton("##bdB", ImVec2(ws.x, wp.y + ws.y - p1.y)))
                            cOpen = false;
                    }
                    if (p0.x > wp.x)
                    {
                        ImGui::SetCursorScreenPos(ImVec2(wp.x, p0.y));
                        if (ImGui::InvisibleButton("##bdL", ImVec2(p0.x - wp.x, p1.y - p0.y)))
                            cOpen = false;
                    }
                    if (p1.x < wp.x + ws.x)
                    {
                        ImGui::SetCursorScreenPos(ImVec2(p1.x, p0.y));
                        if (ImGui::InvisibleButton("##bdR", ImVec2(wp.x + ws.x - p1.x, p1.y - p0.y)))
                            cOpen = false;
                    }

                    dl->AddRectFilled(p0, p1, kPanelBg, 6.0f);
                    dl->AddRect(p0, p1, kLine, 6.0f);
                    dl->AddRectFilledMultiColor(a, b, IM_COL32_WHITE, HueOf(ch), IM_COL32_BLACK, IM_COL32_BLACK);
                    DrawHue(dl, h0, h1);
                    DrawChecker(dl, t0, t1);
                    float rr = 0.0f, gg = 0.0f, bb = 0.0f;
                    ImGui::ColorConvertHSVtoRGB(ch, cs, cv, rr, gg, bb);
                    const ImU32 cc = IM_COL32((int)(rr * 255.0f), (int)(gg * 255.0f), (int)(bb * 255.0f), 255);
                    if (cTarget >= 0 && cTarget < 7)
                        *thCols[cTarget] = (cc & 0x00FFFFFFu) | (*thCols[cTarget] & 0xFF000000u);
                    dl->AddRectFilledMultiColor(t0, t1, cc, IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), cc);
                    RoundCorners(dl, h0, h1, 3.0f, IM_COL32(20, 20, 22, 255));
                    RoundCorners(dl, t0, t1, 3.0f, IM_COL32(20, 20, 22, 255));
                    const ImVec2 sv(a.x + (b.x - a.x) * cs, a.y + (b.y - a.y) * (1.0f - cv));
                    dl->AddCircleFilled(sv, 6.0f, cc);
                    dl->AddCircle(sv, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);
                    const ImVec2 hc(h0.x + (h1.x - h0.x) * ch, (h0.y + h1.y) * 0.5f);
                    dl->AddCircleFilled(hc, 6.0f, HueOf(ch));
                    dl->AddCircle(hc, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);
                    const ImVec2 ac(t0.x + (t1.x - t0.x) * calpha, (t0.y + t1.y) * 0.5f);
                    dl->AddCircleFilled(ac, 6.0f, Fade(cc, calpha));
                    dl->AddCircle(ac, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);
                }

                if (g_espOpen && g_espTarget >= 0 && g_espTarget < g_espSlots)
                {
                    const ImVec2 e0(g_espAnchor.x - 150.0f, g_espAnchor.y + 26.0f), e1(e0.x + 170.0f, e0.y + 142.0f);
                    const ImVec2 ea(e0.x + 8.0f, e0.y + 8.0f), eb(e1.x - 8.0f, e0.y + 94.0f);
                    const ImVec2 eh0(ea.x, e0.y + 102.0f), eh1(eb.x, e0.y + 114.0f);
                    const ImVec2 et0(ea.x, e0.y + 122.0f), et1(eb.x, e0.y + 134.0f);

                    if (e0.y > wp.y)
                    {
                        ImGui::SetCursorScreenPos(ImVec2(wp.x, wp.y));
                        if (ImGui::InvisibleButton("##ebdT", ImVec2(ws.x, e0.y - wp.y)))
                            g_espOpen = false;
        eCtxOpen = false;
                    }
                    if (e1.y < wp.y + ws.y)
                    {
                        ImGui::SetCursorScreenPos(ImVec2(wp.x, e1.y));
                        if (ImGui::InvisibleButton("##ebdB", ImVec2(ws.x, wp.y + ws.y - e1.y)))
                            g_espOpen = false;
        eCtxOpen = false;
                    }
                    if (e0.x > wp.x)
                    {
                        ImGui::SetCursorScreenPos(ImVec2(wp.x, e0.y));
                        if (ImGui::InvisibleButton("##ebdL", ImVec2(e0.x - wp.x, e1.y - e0.y)))
                            g_espOpen = false;
        eCtxOpen = false;
                    }
                    if (e1.x < wp.x + ws.x)
                    {
                        ImGui::SetCursorScreenPos(ImVec2(e1.x, e0.y));
                        if (ImGui::InvisibleButton("##ebdR", ImVec2(wp.x + ws.x - e1.x, e1.y - e0.y)))
                            g_espOpen = false;
        eCtxOpen = false;
                    }

                    dl->AddRectFilled(e0, e1, kPanelBg, 6.0f);
                    dl->AddRect(e0, e1, kLine, 6.0f);
                    dl->AddRectFilledMultiColor(ea, eb, IM_COL32_WHITE, HueOf(eh), IM_COL32_BLACK, IM_COL32_BLACK);
                    DrawHue(dl, eh0, eh1);
                    DrawChecker(dl, et0, et1);

                    float rr = 0.0f, gg = 0.0f, bb = 0.0f;
                    ImGui::ColorConvertHSVtoRGB(eh, es, ev, rr, gg, bb);
                    const ImU32 ecc = IM_COL32((int)(rr * 255.0f), (int)(gg * 255.0f), (int)(bb * 255.0f), (int)(ealpha * 255.0f));
                    *g_espCols[g_espTarget] = ecc;

                    dl->AddRectFilledMultiColor(et0, et1, ecc, IM_COL32(0, 0, 0, 0), IM_COL32(0, 0, 0, 0), ecc);
                    RoundCorners(dl, eh0, eh1, 3.0f, IM_COL32(20, 20, 22, 255));
                    RoundCorners(dl, et0, et1, 3.0f, IM_COL32(20, 20, 22, 255));

                    const ImVec2 esv(ea.x + (eb.x - ea.x) * es, ea.y + (eb.y - ea.y) * (1.0f - ev));
                    dl->AddCircleFilled(esv, 6.0f, ecc);
                    dl->AddCircle(esv, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);

                    const ImVec2 ehc(eh0.x + (eh1.x - eh0.x) * eh, (eh0.y + eh1.y) * 0.5f);
                    dl->AddCircleFilled(ehc, 6.0f, HueOf(eh));
                    dl->AddCircle(ehc, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);

                    const ImVec2 eac(et0.x + (et1.x - et0.x) * ealpha, (et0.y + et1.y) * 0.5f);
                    dl->AddCircleFilled(eac, 6.0f, Fade(ecc, ealpha));
                    dl->AddCircle(eac, 6.0f, IM_COL32(255, 255, 255, 255), 0, 2.0f);
                }
            }

            if (g_uiFont)
            {
                struct Row { const char* label; const char* icon; bool header; };
                static const Row rows[] = {
                    { "Aimbot",        nullptr,             true  },
                    { "Aim",           ICON_FA_CROSSHAIRS,  false },
                    { "Visuals",       nullptr,             true  },
                    { "Visuals",       ICON_FA_EYE,         false },
                    { "Miscellaneous", nullptr,             true  },
                    { "World",         ICON_FA_GLOBE,       false },
                    { "Settings",      ICON_FA_GEAR,        false }
                };

                float tops[5] = { 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };
                int nItems = 0;
                float y = wp.y + 86.0f;
                for (const Row& r : rows)
                {
                    if (r.header) { y += 28.0f; continue; }
                    tops[nItems++] = y;
                    y += 34.0f;
                }

                const float hl = (s_sel >= 0 && s_sel < nItems) ? tops[s_sel] : 0.0f;
                dl->AddRectFilled(ImVec2(wp.x + 8.0f, hl), ImVec2(wp.x + 182.0f, hl + 30.0f), IM_COL32(64, 64, 70, 255), 3.0f);

                y = wp.y + 86.0f;
                int idx = 0;
                for (const Row& r : rows)
                {
                    if (r.header)
                    {
                        dl->AddText(g_hdrFont, 12.0f, ImVec2(wp.x + 14.0f, y + 6.0f), IM_COL32(118, 118, 128, 255), r.label);
                        y += 28.0f;
                        continue;
                    }
                    const ImVec2 r0(wp.x + 8.0f, y), r1(wp.x + 182.0f, y + 30.0f);
                    ImGui::SetCursorScreenPos(r0);
                    ImGui::PushID(200 + idx);
                    const bool clicked = ImGui::InvisibleButton("##nav", ImVec2(174.0f, 30.0f));
                    const bool hot = ImGui::IsItemHovered();
                    ImGui::PopID();
                    if (clicked)
                        s_sel = idx;
                    const bool on = (s_sel == idx);
                    if (hot && !on)
                        dl->AddRectFilled(r0, r1, kHover, 3.0f);
                    if (g_iconFont)
                        dl->AddText(g_iconFont, 15.0f, ImVec2(r0.x + 9.0f, y + 8.0f), kPink, r.icon);
                    dl->AddText(g_uiFont, 15.0f, ImVec2(r0.x + 32.0f, y + 7.0f), on ? IM_COL32(255, 255, 255, 255) : IM_COL32(226, 226, 233, 255), r.label);
                    y += 34.0f;
                    ++idx;
                }
            }

            if (ctxOpen)
            {
                static const char* ctxItems[3] = { "Reset", "Copy hex", "Paste hex" };
                const float cw2 = 148.0f, ih = 22.0f;
                ImVec2 m0(ctxPos.x, ctxPos.y);
                const float mh = 8.0f + ih * 3.0f;
                if (m0.x + cw2 > wp.x + ws.x - 6.0f) m0.x = wp.x + ws.x - 6.0f - cw2;
                if (m0.y + mh > wp.y + ws.y - 6.0f) m0.y = wp.y + ws.y - 6.0f - mh;
                const ImVec2 m1(m0.x + cw2, m0.y + mh);
                dl->AddRectFilled(m0, m1, kPanelBg, 5.0f);
                dl->AddRect(ImVec2(m0.x + 0.5f, m0.y + 0.5f), ImVec2(m1.x - 0.5f, m1.y - 0.5f), kLine, 5.0f);
                bool anyHot = false;
                for (int k = 0; k < 3; ++k)
                {
                    const ImVec2 r0(m0.x + 4.0f, m0.y + 4.0f + ih * (float)k), r1(m1.x - 4.0f, r0.y + ih - 2.0f);
                    ImGui::SetCursorScreenPos(r0);
                    ImGui::PushID(1500 + k);
                    const bool clicked = ImGui::InvisibleButton("##ctx", ImVec2(r1.x - r0.x, r1.y - r0.y));
                    const bool hot = ImGui::IsItemHovered();
                    ImGui::PopID();
                    if (hot)
                    {
                        dl->AddRectFilled(r0, r1, kHover, 3.0f);
                        anyHot = true;
                    }
                    dl->AddText(g_uiFont, 13.0f, ImVec2(r0.x + 8.0f, r0.y + 3.0f), hot ? kPink : kText, ctxItems[k]);
                    if (!clicked) continue;

                    const ImU32 cur = *thCols[ctxTarget];
                    if (k == 0)
                    {
                        *thCols[ctxTarget] = thDefaults[ctxTarget];
                    }
                    else if (k == 1)
                    {
                        char hex[16];
                        snprintf(hex, sizeof(hex), "#%02X%02X%02X",
                            (int)((cur >> IM_COL32_R_SHIFT) & 0xFF), (int)((cur >> IM_COL32_G_SHIFT) & 0xFF), (int)((cur >> IM_COL32_B_SHIFT) & 0xFF));
                        ImGui::SetClipboardText(hex);
                    }
                    else
                    {
                        const char* s = ImGui::GetClipboardText();
                        while (s && *s && !std::isxdigit((unsigned char)*s)) ++s;
                        unsigned v = 0;
                        int n = 0;
                        while (s && *s && std::isxdigit((unsigned char)*s) && n < 6)
                        {
                            const char c = *s++;
                            v = v * 16 + (unsigned)((c >= '0' && c <= '9') ? c - '0' : (c | 0x20) - 'a' + 10);
                            ++n;
                        }
                        if (n == 6)
                            *thCols[ctxTarget] = IM_COL32((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF, 255) & 0x00FFFFFFu | (cur & 0xFF000000u);
                    }
                    ctxOpen = false;
                }
                if (ctxFrame != ImGui::GetFrameCount())
                {
                    if (ImGui::IsMouseClicked(0) && !anyHot)
                        ctxOpen = false;
                    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) && !anyHot)
                        ctxOpen = false;
                }
            }

            if (eCtxOpen)
            {
                static const char* eCtxItems[3] = { "Reset", "Copy hex", "Paste hex" };
                const float cw2 = 148.0f, ih = 22.0f;
                ImVec2 m0(eCtxPos.x, eCtxPos.y);
                const float mh = 8.0f + ih * 3.0f;
                if (m0.x + cw2 > wp.x + ws.x - 6.0f) m0.x = wp.x + ws.x - 6.0f - cw2;
                if (m0.y + mh > wp.y + ws.y - 6.0f) m0.y = wp.y + ws.y - 6.0f - mh;
                const ImVec2 m1(m0.x + cw2, m0.y + mh);
                dl->AddRectFilled(m0, m1, kPanelBg, 5.0f);
                dl->AddRect(ImVec2(m0.x + 0.5f, m0.y + 0.5f), ImVec2(m1.x - 0.5f, m1.y - 0.5f), kLine, 5.0f);
                bool anyHot = false;
                for (int k = 0; k < 3; ++k)
                {
                    const ImVec2 r0(m0.x + 4.0f, m0.y + 4.0f + ih * (float)k), r1(m1.x - 4.0f, r0.y + ih - 2.0f);
                    ImGui::SetCursorScreenPos(r0);
                    ImGui::PushID(1540 + k);
                    const bool clicked = ImGui::InvisibleButton("##ectx", ImVec2(r1.x - r0.x, r1.y - r0.y));
                    const bool hot = ImGui::IsItemHovered();
                    ImGui::PopID();
                    if (hot)
                    {
                        dl->AddRectFilled(r0, r1, kHover, 3.0f);
                        anyHot = true;
                    }
                    dl->AddText(g_uiFont, 13.0f, ImVec2(r0.x + 8.0f, r0.y + 3.0f), hot ? kPink : kText, eCtxItems[k]);
                    if (!clicked) continue;

                    const ImU32 cur = *g_espCols[eCtxTarget];
                    if (k == 0)
                    {
                        *g_espCols[eCtxTarget] = g_espColDefault[eCtxTarget];
                    }
                    else if (k == 1)
                    {
                        char hex[16];
                        snprintf(hex, sizeof(hex), "#%02X%02X%02X",
                            (int)((cur >> IM_COL32_R_SHIFT) & 0xFF), (int)((cur >> IM_COL32_G_SHIFT) & 0xFF), (int)((cur >> IM_COL32_B_SHIFT) & 0xFF));
                        ImGui::SetClipboardText(hex);
                    }
                    else
                    {
                        const char* s = ImGui::GetClipboardText();
                        while (s && *s && !std::isxdigit((unsigned char)*s)) ++s;
                        unsigned v = 0;
                        int n = 0;
                        while (s && *s && std::isxdigit((unsigned char)*s) && n < 6)
                        {
                            const char c = *s++;
                            v = v * 16 + (unsigned)((c >= '0' && c <= '9') ? c - '0' : (c | 0x20) - 'a' + 10);
                            ++n;
                        }
                        if (n == 6)
                            *g_espCols[eCtxTarget] = IM_COL32((v >> 16) & 0xFF, (v >> 8) & 0xFF, v & 0xFF, 255) & 0x00FFFFFFu | (cur & 0xFF000000u);
                    }
                    eCtxOpen = false;
                }
                if (eCtxFrame != ImGui::GetFrameCount())
                {
                    if (ImGui::IsMouseClicked(0) && !anyHot)
                        eCtxOpen = false;
                    if (ImGui::IsMouseClicked(ImGuiMouseButton_Right) && !anyHot)
                        eCtxOpen = false;
                }
            }

            if (cfgToastT > 0.0f)
            {
                cfgToastT -= io.DeltaTime;
                const float tw = 236.0f;
                const ImVec2 tp(wp.x + ws.x - tw - 16.0f, wp.y + ws.y - 80.0f);
                ImGui::SetNextWindowPos(tp);
                ImGui::SetNextWindowSize(ImVec2(tw, 64.0f));
                ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
                ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
                ImGui::Begin("##toast", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoSavedSettings
                    | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoFocusOnAppearing
                    | ImGuiWindowFlags_NoNavFocus);
                ImGui::InvisibleButton("##toastDismiss", ImVec2(tw, 64.0f));
                if (ImGui::IsItemClicked())
                    cfgToastT = 0.0f;

                ImGui::SetCursorScreenPos(ImVec2(tp.x + tw - 34.0f, tp.y + 12.0f));
                ImGui::PushID(2800);
                if (ImGui::InvisibleButton("##toastX", ImVec2(24.0f, 24.0f)))
                    cfgToastT = 0.0f;
                ImGui::PopID();

                ImGui::End();
                ImGui::PopStyleVar(2);
                DrawToast(dl, g_uiFont, tp, tw, "Config saved", cfgToastBody, ICON_FA_SAVE);
            }
        }
        ImGui::End();
        ImGui::PopStyleColor();
        ImGui::PopStyleVar(3);
    }
}


















