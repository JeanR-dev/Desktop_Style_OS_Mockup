#include "NotepadView.h"
#include "imgui.h"
#include <cfloat>

namespace {
    bool open = false, focus = false;
    // Retained across closing/reopening, until the application exits.
    char text[65536] = "Welcome to CSOPESY Notepad!\nType your notes here.";
}
void NotepadView::Open() { open = true; focus = true; }
bool NotepadView::IsOpen() { return open; }
void NotepadView::Render() {
    if (!open) return;
    const float fs = ImGui::GetFontSize();
    ImGui::SetNextWindowSize(ImVec2(fs * 42, fs * 30), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(90, 70), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(fs * 24, fs * 14), ImVec2(FLT_MAX, FLT_MAX));
    if (focus) { ImGui::SetNextWindowFocus(); focus = false; }
    if (ImGui::Begin("Untitled - Notepad", &open)) {
        if (ImGui::Button("Clear")) ImGui::OpenPopup("Clear notes?");
        ImGui::SameLine();
        ImGui::TextDisabled("Notes are kept for this session.");
        if (ImGui::BeginPopupModal("Clear notes?", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextUnformatted("Discard all text in this note?");
            if (ImGui::Button("Clear", ImVec2(100, 0))) {
                text[0] = '\0'; ImGui::CloseCurrentPopup();
            }
            ImGui::SameLine();
            if (ImGui::Button("Cancel", ImVec2(100, 0))) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        float height = ImGui::GetContentRegionAvail().y - ImGui::GetFrameHeightWithSpacing();
        ImGui::InputTextMultiline("##notes", text, sizeof(text), ImVec2(-1, height > fs * 3 ? height : fs * 3));
        int characters = 0, lines = 1;
        for (const unsigned char* p = reinterpret_cast<const unsigned char*>(text); *p; ++p) {
            if ((*p & 0xC0) != 0x80) ++characters;
            if (*p == '\n') ++lines;
        }
        ImGui::Text("Characters: %d  |  Lines: %d", characters, lines);
    }
    ImGui::End();
}
