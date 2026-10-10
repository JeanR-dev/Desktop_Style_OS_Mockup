#include "BootView.h"
#include "imgui.h"
#include <cmath>
#include <cfloat>

bool BootView::Render(float elapsed, float duration)
{
    ImGuiViewport* vp = ImGui::GetMainViewport();
    ImDrawList* dl = ImGui::GetForegroundDrawList();
    ImVec2 min = vp->Pos;
    ImVec2 max = ImVec2(vp->Pos.x + vp->Size.x, vp->Pos.y + vp->Size.y);
    float cx = (min.x + max.x) * 0.5f;
    float cy = (min.y + max.y) * 0.5f;
    float s  = ImGui::GetStyle().FontScaleDpi;

    // Black background
    dl->AddRectFilled(min, max, IM_COL32(0, 0, 0, 255));

    // Title text
    const char* title = "CSOPESY";
    float titleSize = ImGui::GetFontSize() * 4.0f;
    ImVec2 ts = ImGui::GetFont()->CalcTextSizeA(titleSize, FLT_MAX, 0.0f, title);

    const char* lines[] = {
        "CSOPESY Operating System Emulator v1.0",
        "",
        "Created by:",
        "Alec Nono",
        "Jean Ponce",
        "Sian Obregon",
        "Prince Sy"
    };
    const int lineCount = IM_ARRAYSIZE(lines);
    float subSize = ImGui::GetFontSize() * 1.25f;
    float lineH   = subSize * 1.2f;
    float subH    = lineH * lineCount;

    float barW = 200 * s, barH = 18 * s;
    float gapTitle = 15 * s, gapBar = 30 * s;

    float totalH = ts.y + gapTitle + subH + gapBar + barH;
    float y = cy - totalH * 0.5f;

    // Title
    dl->AddText(ImGui::GetFont(), titleSize,
                ImVec2(cx - ts.x * 0.5f, y),
                IM_COL32(50, 110, 230, 255), title);
    y += ts.y + gapTitle;

    // Subtext, each line centered
    for (int i = 0; i < lineCount; i++) {
        ImVec2 ls = ImGui::GetFont()->CalcTextSizeA(subSize, FLT_MAX, 0.0f, lines[i]);
        // Slightly dimmer for the credits lines
        ImU32 col = (i < 2) ? IM_COL32(255, 255, 255, 255) : IM_COL32(200, 200, 200, 255);
        dl->AddText(ImGui::GetFont(), subSize,
                    ImVec2(cx - ls.x * 0.5f, y),
                    col, lines[i]);
        y += lineH;
    }
    y += gapBar;

    // Loading bar
    ImVec2 bMin(cx - barW * 0.5f, y);
    ImVec2 bMax(cx + barW * 0.5f, y + barH);
    dl->AddRect(bMin, bMax, IM_COL32(180, 180, 180, 255), 4.0f * s, 0, 2.0f);

    float blockW = 12 * s, gap = 3 * s;
    float travel = barW + 3 * (blockW + gap);
    float t = fmodf(elapsed * 0.8f, 1.0f);
    float x0 = bMin.x - 3 * (blockW + gap) + t * travel;

    dl->PushClipRect(ImVec2(bMin.x + 3 * s, bMin.y + 3 * s),
                     ImVec2(bMax.x - 3 * s, bMax.y - 3 * s), true);
    for (int i = 0; i < 6; i++) {
        float x = x0 + i * (blockW + gap);
        dl->AddRectFilled(ImVec2(x, bMin.y + 3 * s),
                          ImVec2(x + blockW, bMax.y - 3 * s),
                          IM_COL32(50, 110, 230, 255), 2.0f * s);
    }
    dl->PopClipRect();

    return elapsed >= duration;
}