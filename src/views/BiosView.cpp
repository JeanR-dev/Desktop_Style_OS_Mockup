#include "BiosView.h"
#include "imgui.h"
#include <cstdio>
#include <algorithm>

bool BiosView::Render(float elapsed, float duration)
{
    static const char* lines[] = {
        "CSOPESY MO4 - Desktop Style OS Mock-up",
        "Released: 10/10/26",
        "",
        "",
        "Memory Test:",
        "@RAM",                         // special line: animated RAM check
        "",
        "",
        "CPU Type: Pentium III",
        "BIOS Version: BCN SIT 2018-2026 Special CSOPESY",
        "Main Processor: Pentium III",
        "Numeric Processor: Built-in",
        "",
        "Primary Master:   420 MB WDCAC2420H",
        "Primary Slave:    None",
        "Secondary Master: CD-ROM LTN-305A",
        "Secondary Slave:  None",
        "",
    };
    const int lineCount = IM_ARRAYSIZE(lines);

    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImVec2 min = vp->Pos;
    ImVec2 max = ImVec2(vp->Pos.x + vp->Size.x, vp->Pos.y + vp->Size.y);
    float s = ImGui::GetStyle().FontScaleDpi;

    // Black background
    dl->AddRectFilled(min, max, IM_COL32(0, 0, 0, 255));

    ImFont* font = ImGui::GetFont();
    float fontSize = ImGui::GetFontSize() * 1.1f;
    float lineH = fontSize * 1.25f;
    ImU32 white = IM_COL32(230, 230, 230, 255);

    // Lines appear one after another, finishing at ~75% of the duration
    float interval = (duration * 0.75f) / lineCount;
    float x = min.x + 8 * s;
    float y = min.y + 8 * s;

    for (int i = 0; i < lineCount; i++) {
        float revealAt = i * interval;
        if (elapsed < revealAt)
            break;

        char buf[64];
        const char* text = lines[i];

        if (text[0] == '@') {  // RAM check counts up over 0.8s
            float p = std::min((elapsed - revealAt) / 0.8f, 1.0f);
            int ram = (int)(64000 * p);
            if (p >= 1.0f) snprintf(buf, sizeof(buf), "Checking RAM : %dK OK", ram);
            else           snprintf(buf, sizeof(buf), "Checking RAM : %dK", ram);
            text = buf;
        }

        dl->AddText(font, fontSize, ImVec2(x, y + i * lineH), white, text);
    }

    return elapsed >= duration;
}