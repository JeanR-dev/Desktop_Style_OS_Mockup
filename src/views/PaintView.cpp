#include "PaintView.h"
#include "imgui.h"
#include <vector>
#include <algorithm>
#include <cfloat>

namespace {
    bool open = false, focus = false, drawing = false, eraser = false;
    float color[3] = {0.1f, 0.2f, 0.8f}, brush = 4;
    struct Stroke { ImU32 color; float width; std::vector<ImVec2> points; };
    std::vector<Stroke> strokes;
}
void PaintView::Open() { open = true; focus = true; }
bool PaintView::IsOpen() { return open; }
void PaintView::Render() {
    if (!open) { drawing = false; return; }
    const float fs = ImGui::GetFontSize();
    ImGui::SetNextWindowSize(ImVec2(fs * 52, fs * 36), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(150, 100), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(fs * 36, fs * 22), ImVec2(FLT_MAX, FLT_MAX));
    if (focus) { ImGui::SetNextWindowFocus(); focus = false; }
    if (ImGui::Begin("Untitled - Paint", &open)) {
        ImGui::Checkbox("Eraser", &eraser);
        ImGui::SameLine();
        ImGui::SetNextItemWidth(fs * 12); ImGui::ColorEdit3("Color", color, ImGuiColorEditFlags_NoInputs);
        ImGui::SetNextItemWidth(fs * 14); ImGui::SliderFloat("Brush size", &brush, 1, 24, "%.0f px");
        if (ImGui::Button("Undo") && !strokes.empty()) { strokes.pop_back(); drawing = false; }
        ImGui::SameLine();
        if (ImGui::Button("Clear")) ImGui::OpenPopup("Clear canvas?");
        if (ImGui::BeginPopupModal("Clear canvas?", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
            ImGui::TextUnformatted("Discard the entire drawing?");
            if (ImGui::Button("Clear")) { strokes.clear(); drawing = false; ImGui::CloseCurrentPopup(); }
            ImGui::SameLine();
            if (ImGui::Button("Cancel")) ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
        }
        ImGui::TextDisabled("Drag to draw. Artwork is kept for this session.");
        const ImVec2 origin = ImGui::GetCursorScreenPos();
        ImVec2 size = ImGui::GetContentRegionAvail();
        size.x = std::max(size.x, 1.0f); size.y = std::max(size.y, 1.0f);
        ImGui::InvisibleButton("##canvas", size, ImGuiButtonFlags_MouseButtonLeft);
        const bool hovered = ImGui::IsItemHovered();
        const ImVec2 mouse = ImGui::GetIO().MousePos;
        const ImVec2 point(mouse.x - origin.x, mouse.y - origin.y);
        if (hovered && ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            strokes.push_back({eraser ? IM_COL32_WHITE : ImGui::ColorConvertFloat4ToU32(ImVec4(color[0], color[1], color[2], 1)), brush, {point}});
            drawing = true;
        }
        if (drawing && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            if (!hovered) drawing = false; // Prevent connecting across an excursion outside the canvas.
            else if (!strokes.empty()) {
                auto& points = strokes.back().points;
                if (point.x != points.back().x || point.y != points.back().y) points.push_back(point);
            }
        } else drawing = false;
        auto* dl = ImGui::GetWindowDrawList();
        const ImVec2 end(origin.x + size.x, origin.y + size.y);
        dl->AddRectFilled(origin, end, IM_COL32_WHITE);
        dl->PushClipRect(origin, end, true);
        for (const auto& stroke : strokes) {
            for (size_t i = 0; i < stroke.points.size(); ++i) {
                ImVec2 p(origin.x + stroke.points[i].x, origin.y + stroke.points[i].y);
                dl->AddCircleFilled(p, stroke.width * 0.5f, stroke.color);
                if (i) dl->AddLine(ImVec2(origin.x + stroke.points[i-1].x, origin.y + stroke.points[i-1].y), p, stroke.color, stroke.width);
            }
        }
        dl->PopClipRect();
        dl->AddRect(origin, end, IM_COL32(120, 120, 120, 255));
    } else drawing = false;
    ImGui::End();
}
