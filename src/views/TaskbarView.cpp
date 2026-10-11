#include "TaskbarView.h"
#include "NotepadView.h"
#include "TaskManagerView.h"
#include "CalculatorView.h"
#include "PaintView.h"
#include "imgui.h"
#include <ctime>
#include <cstdio>
#include <cstring>
#include <algorithm>

namespace {
    // Windows XP "Luna" palette
    const ImU32 kBarTop     = IM_COL32(36, 94, 220, 255);
    const ImU32 kBarBottom  = IM_COL32(20, 62, 187, 255);
    const ImU32 kBarHiLine  = IM_COL32(95, 150, 250, 255);
    const ImU32 kStartTop   = IM_COL32(94, 190, 84, 255);
    const ImU32 kStartBot   = IM_COL32(44, 134, 38, 255);
    const ImU32 kStartHover = IM_COL32(112, 208, 102, 255);
    const ImU32 kTrayTop    = IM_COL32(24, 140, 238, 255);
    const ImU32 kTrayBot    = IM_COL32(14, 96, 205, 255);
    const ImU32 kMenuHeader = IM_COL32(22, 78, 210, 255);
    const ImU32 kMenuFooter = IM_COL32(40, 100, 220, 255);
    const ImU32 kRightPane  = IM_COL32(211, 229, 250, 255);
    const ImU32 kSelect     = IM_COL32(49, 106, 197, 255);
    const ImU32 kWhite      = IM_COL32(255, 255, 255, 255);
    const ImU32 kText       = IM_COL32(0, 0, 0, 255);

    bool g_startOpen = false;

    struct MenuEntry { const char* label; const char* sub; bool bold; };

    const MenuEntry kLeft[] = {
        { "Internet",       "Internet Explorer", true  },
        { "E-mail",         "Outlook Express",   true  },
        { "Notepad",        nullptr,             false },
        { "Calculator",     nullptr,             false },
        { "Paint",          nullptr,             false },
        { "Task Manager",   nullptr,             false },
        { "Command Prompt", nullptr,             false },
    };
    const char* kRight[] = {
        "My Documents", "My Pictures", "My Music", "My Computer",
        "Control Panel", "Printers and Faxes", "Help and Support", "Search", "Run...",
    };

    // Draws one selectable row; returns true if clicked
    bool MenuRow(const char* id, ImVec2 pos, ImVec2 size, const char* label, const char* sub, bool bold, ImU32 normalText) {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        ImGui::SetCursorScreenPos(pos);
        ImGui::InvisibleButton(id, size);
        bool hovered = ImGui::IsItemHovered();
        if (hovered) dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y), kSelect);
        ImU32 col = hovered ? kWhite : normalText;
        float fs = ImGui::GetFontSize();
        float pad = fs * 0.8f;
        // placeholder icon square
        float icon = size.y * 0.6f;
        float iy = pos.y + (size.y - icon) * 0.5f;
        dl->AddRectFilled(ImVec2(pos.x + pad * 0.5f, iy), ImVec2(pos.x + pad * 0.5f + icon, iy + icon),
                          bold ? IM_COL32(80, 150, 230, 255) : IM_COL32(150, 170, 200, 255), 3.0f);
        float tx = pos.x + pad + icon;
        if (sub) {
            dl->AddText(ImVec2(tx, pos.y + size.y * 0.5f - fs * 1.05f), col, label);
            dl->AddText(ImVec2(tx, pos.y + size.y * 0.5f), hovered ? kWhite : IM_COL32(110, 110, 110, 255), sub);
        } else {
            dl->AddText(ImVec2(tx, pos.y + (size.y - fs) * 0.5f), col, label);
        }
        return ImGui::IsItemClicked();
    }
}

void TaskbarView::Render(bool& requestExit) {
    NotepadView::Render();
    CalculatorView::Render();
    PaintView::Render();
    TaskManagerView::Render();
    ImGuiViewport* vp = ImGui::GetMainViewport();
    const float fs = ImGui::GetFontSize();
    const float barH = fs * 2.3f;

    ImVec2 barPos(vp->WorkPos.x, vp->WorkPos.y + vp->WorkSize.y - barH);
    ImVec2 barSize(vp->WorkSize.x, barH);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize |
                             ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar |
                             ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoNav;

    // ---- Start menu (drawn first so the taskbar's Start button stays on top of it) ----
    bool clickedStart = false;
    ImVec2 startMin(barPos.x, barPos.y);
    ImVec2 startMax(barPos.x + fs * 7.5f, barPos.y + barH);

    ImGui::SetNextWindowPos(barPos);
    ImGui::SetNextWindowSize(barSize);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::Begin("Taskbar", nullptr, flags | ImGuiWindowFlags_NoFocusOnAppearing);
    {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        ImVec2 bMax(barPos.x + barSize.x, barPos.y + barSize.y);
        dl->AddRectFilledMultiColor(barPos, bMax, kBarTop, kBarTop, kBarBottom, kBarBottom);
        dl->AddLine(barPos, ImVec2(bMax.x, barPos.y), kBarHiLine, 2.0f);

        // Start button
        ImGui::SetCursorScreenPos(startMin);
        ImGui::InvisibleButton("##start", ImVec2(startMax.x - startMin.x, barH));
        bool hov = ImGui::IsItemHovered();
        clickedStart = ImGui::IsItemClicked();
        ImU32 top = (hov || g_startOpen) ? kStartHover : kStartTop;
        dl->AddRectFilledMultiColor(startMin, startMax, top, top, kStartBot, kStartBot);
        dl->AddRect(startMin, startMax, IM_COL32(30, 90, 25, 255), 0.0f, 0, 1.0f);
        const char* startLabel = "start";
        ImVec2 ts = ImGui::CalcTextSize(startLabel);
        float scale = 1.35f;
        ImFont* font = ImGui::GetFont();
        float bigSize = fs * scale;
        ImVec2 tp(startMin.x + fs * 2.2f, startMin.y + (barH - bigSize) * 0.5f);
        dl->AddText(font, bigSize, ImVec2(tp.x + 1, tp.y + 1), IM_COL32(0, 0, 0, 120), startLabel);
        dl->AddText(font, bigSize, tp, kWhite, startLabel);
        (void)ts;
        // flag logo
        float lg = barH * 0.5f, lx = startMin.x + fs * 0.7f, ly = startMin.y + (barH - lg) * 0.5f, h = lg * 0.46f;
        dl->AddRectFilled(ImVec2(lx, ly), ImVec2(lx + h, ly + h), IM_COL32(240, 80, 40, 255));
        dl->AddRectFilled(ImVec2(lx + h + 2, ly), ImVec2(lx + 2 * h + 2, ly + h), IM_COL32(110, 200, 60, 255));
        dl->AddRectFilled(ImVec2(lx, ly + h + 2), ImVec2(lx + h, ly + 2 * h + 2), IM_COL32(60, 140, 240, 255));
        dl->AddRectFilled(ImVec2(lx + h + 2, ly + h + 2), ImVec2(lx + 2 * h + 2, ly + 2 * h + 2), IM_COL32(250, 210, 50, 255));

        // System tray with clock
        char clockBuf[16];
        std::time_t now = std::time(nullptr);
        std::tm* lt = std::localtime(&now);
        std::strftime(clockBuf, sizeof(clockBuf), "%I:%M:%S %p", lt);
        const char* c = (clockBuf[0] == '0') ? clockBuf + 1 : clockBuf;
        ImVec2 cs = ImGui::CalcTextSize(c);
        float trayW = cs.x + fs * 2.5f;
        ImVec2 trayMin(bMax.x - trayW, barPos.y + 2);
        const float appWidth = std::min(fs * 10.5f, (trayMin.x - startMax.x - fs * 2.0f) / 4);
        auto appButton = [&](const char* id, const char* label, float x, bool running, bool notes) {
            const ImVec2 pos(x, barPos.y + 3), size(std::max(appWidth, fs * 2.5f), barH - 6);
            if (pos.x + size.x > trayMin.x - 4) return false;
            ImGui::SetCursorScreenPos(pos);
            ImGui::InvisibleButton(id, size);
            dl->AddRectFilled(pos, ImVec2(pos.x + size.x, pos.y + size.y),
                running ? IM_COL32(15, 55, 150, 255) : ImGui::IsItemHovered() ? kBarHiLine : kBarTop, 3);
            float ix = pos.x + fs * 0.5f, iy = pos.y + size.y * 0.2f;
            dl->AddRectFilled(ImVec2(ix, iy), ImVec2(ix + fs, iy + size.y * 0.6f),
                notes ? kWhite : IM_COL32(35, 210, 100, 255), 2);
            if (notes) for (int line = 1; line <= 3; ++line)
                dl->AddLine(ImVec2(ix + 2, iy + line * size.y * 0.13f), ImVec2(ix + fs - 2, iy + line * size.y * 0.13f), kBarBottom);
            dl->PushClipRect(pos, ImVec2(pos.x + size.x, pos.y + size.y), true);
            if (size.x >= ImGui::CalcTextSize(label).x + fs * 2.5f)
                dl->AddText(ImVec2(ix + fs * 1.5f, pos.y + (size.y - fs) * 0.5f), kWhite, label);
            dl->PopClipRect();
            if (ImGui::IsItemHovered()) ImGui::SetTooltip("%s", label);
            if (running) dl->AddLine(ImVec2(pos.x + 3, pos.y + size.y - 2), ImVec2(pos.x + size.x - 3, pos.y + size.y - 2), kWhite, 2);
            return ImGui::IsItemClicked();
        };
        if (appButton("##notepad", "Notepad", startMax.x + fs * 0.5f, NotepadView::IsOpen(), true)) {
            NotepadView::Open(); g_startOpen = false;
        }
        if (appButton("##taskmanager", "Task Manager", startMax.x + fs * 0.5f + (appWidth + fs * 0.3f), TaskManagerView::IsOpen(), false)) {
            TaskManagerView::Open(); g_startOpen = false;
        }
        if (appButton("##calculator", "Calculator", startMax.x + fs * 0.5f + 2 * (appWidth + fs * 0.3f), CalculatorView::IsOpen(), false)) {
            CalculatorView::Open(); g_startOpen = false;
        }
        if (appButton("##paint", "Paint", startMax.x + fs * 0.5f + 3 * (appWidth + fs * 0.3f), PaintView::IsOpen(), false)) {
            PaintView::Open(); g_startOpen = false;
        }
        dl->AddRectFilledMultiColor(trayMin, bMax, kTrayTop, kTrayTop, kTrayBot, kTrayBot);
        dl->AddLine(trayMin, ImVec2(trayMin.x, bMax.y), IM_COL32(10, 60, 150, 255), 1.0f);
        dl->AddCircleFilled(ImVec2(trayMin.x + fs * 0.9f, barPos.y + barH * 0.5f), fs * 0.3f, IM_COL32(230, 230, 240, 255));
        dl->AddText(ImVec2(bMax.x - cs.x - fs * 0.8f, barPos.y + (barH - cs.y) * 0.5f), kWhite, c);
    }
    ImGui::End();
    ImGui::PopStyleVar(2);

    if (clickedStart) g_startOpen = !g_startOpen;
    if (g_startOpen && ImGui::IsKeyPressed(ImGuiKey_Escape)) g_startOpen = false;

    if (!g_startOpen) return;

    // ---- Start menu ----
    const float menuW = fs * 29.0f, menuH = fs * 34.0f;
    const float headerH = fs * 3.4f, footerH = fs * 2.6f;
    ImVec2 mPos(barPos.x, barPos.y - menuH);

    ImGui::SetNextWindowPos(mPos);
    ImGui::SetNextWindowSize(ImVec2(menuW, menuH));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::Begin("StartMenu", nullptr, flags | ImGuiWindowFlags_NoSavedSettings);
    {
        ImDrawList* dl = ImGui::GetWindowDrawList();
        ImVec2 mMax(mPos.x + menuW, mPos.y + menuH);
        float half = menuW * 0.55f;
        dl->AddRectFilled(mPos, mMax, kWhite, 8.0f, ImDrawFlags_RoundCornersTop);
        // header
        dl->AddRectFilled(mPos, ImVec2(mMax.x, mPos.y + headerH), kMenuHeader, 8.0f, ImDrawFlags_RoundCornersTop);
        float av = headerH * 0.72f;
        ImVec2 avMin(mPos.x + fs * 0.8f, mPos.y + (headerH - av) * 0.5f);
        dl->AddRectFilled(avMin, ImVec2(avMin.x + av, avMin.y + av), IM_COL32(240, 200, 60, 255), 6.0f);
        dl->AddRect(avMin, ImVec2(avMin.x + av, avMin.y + av), kWhite, 6.0f, 0, 2.0f);
        dl->AddText(ImGui::GetFont(), fs * 1.4f, ImVec2(avMin.x + av + fs, mPos.y + (headerH - fs * 1.4f) * 0.5f), kWhite, "Administrator");
        // panes
        float bodyTop = mPos.y + headerH, bodyBot = mMax.y - footerH;
        dl->AddRectFilled(ImVec2(mPos.x + half, bodyTop), ImVec2(mMax.x, bodyBot), kRightPane);
        dl->AddLine(ImVec2(mPos.x + half, bodyTop), ImVec2(mPos.x + half, bodyBot), IM_COL32(150, 180, 220, 255));
        // footer
        dl->AddRectFilled(ImVec2(mPos.x, bodyBot), mMax, kMenuFooter, 0.0f);

        // left column
        float rowH = fs * 2.6f, smallH = fs * 2.0f;
        float y = bodyTop + fs * 0.4f;
        char id[32];
        int n = 0;
        for (const MenuEntry& e : kLeft) {
            if (!e.bold && n > 0 && kLeft[n - 1].bold)
                { dl->AddLine(ImVec2(mPos.x + fs, y + 2), ImVec2(mPos.x + half - fs, y + 2), IM_COL32(200, 200, 200, 255)); y += fs * 0.5f; }
            std::snprintf(id, sizeof(id), "##l%d", n);
            float h = e.bold ? rowH : smallH;
            if (MenuRow(id, ImVec2(mPos.x, y), ImVec2(half, h), e.label, e.sub, e.bold, kText)) {
                if (std::strcmp(e.label, "Notepad") == 0) NotepadView::Open();
                if (std::strcmp(e.label, "Task Manager") == 0) TaskManagerView::Open();
                g_startOpen = false;
            }
            y += h; n++;
        }
        float allY = bodyBot - smallH - fs * 0.4f;
        dl->AddLine(ImVec2(mPos.x + fs, allY - 3), ImVec2(mPos.x + half - fs, allY - 3), IM_COL32(200, 200, 200, 255));
        if (MenuRow("##all", ImVec2(mPos.x, allY), ImVec2(half, smallH), "All Programs  >", nullptr, true, kText)) g_startOpen = false;

        // right column
        y = bodyTop + fs * 0.4f;
        n = 0;
        for (const char* r : kRight) {
            std::snprintf(id, sizeof(id), "##r%d", n);
            if (MenuRow(id, ImVec2(mPos.x + half, y), ImVec2(menuW - half, smallH), r, nullptr, n < 4, IM_COL32(20, 40, 100, 255)))
                g_startOpen = false;
            y += smallH; n++;
            if (n == 4) y += fs * 0.5f;
        }

        // footer buttons
        float fy = bodyBot + (footerH - fs * 1.8f) * 0.5f;
        auto footerBtn = [&](const char* id2, const char* label, float x, ImU32 iconCol) {
            ImVec2 sz(ImGui::CalcTextSize(label).x + fs * 2.6f, fs * 1.8f);
            ImGui::SetCursorScreenPos(ImVec2(x, fy));
            ImGui::InvisibleButton(id2, sz);
            if (ImGui::IsItemHovered()) dl->AddRectFilled(ImVec2(x, fy), ImVec2(x + sz.x, fy + sz.y), IM_COL32(255, 255, 255, 50), 3.0f);
            dl->AddRectFilled(ImVec2(x + fs * 0.4f, fy + fs * 0.35f), ImVec2(x + fs * 1.5f, fy + fs * 1.45f), iconCol, 3.0f);
            dl->AddText(ImVec2(x + fs * 1.9f, fy + (sz.y - fs) * 0.5f), kWhite, label);
            return ImGui::IsItemClicked();
        };
        float fx = mMax.x - menuW * 0.5f;
        auto logoff = footerBtn("##logoff", "Log Off", fx - fs * 6.0f, IM_COL32(240, 190, 50, 255));
        auto off = footerBtn("##off", "Turn Off Computer", fx + fs * 0.5f, IM_COL32(220, 60, 40, 255));
        if (logoff) g_startOpen = false;
        if (off) { requestExit = true; g_startOpen = false; }
    }
    // click outside menu (and not on the Start button) closes it
    bool focused = ImGui::IsWindowHovered(ImGuiHoveredFlags_RootAndChildWindows);
    ImGui::End();
    ImGui::PopStyleVar(2);

    ImVec2 mp = ImGui::GetIO().MousePos;
    bool onStart = mp.x >= startMin.x && mp.x <= startMax.x && mp.y >= startMin.y && mp.y <= startMax.y;
    if (!clickedStart && !focused && !onStart && ImGui::IsMouseClicked(ImGuiMouseButton_Left))
        g_startOpen = false;
}
