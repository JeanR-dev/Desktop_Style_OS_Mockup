#include "CalculatorView.h"
#include "imgui.h"
#include <string>
#include <cmath>
#include <cstdio>

namespace {
    bool open = false, focus = false, fresh = true, error = false;
    std::string entry = "0";
    double accumulator = 0;
    char operation = 0;
    void reset() { entry = "0"; accumulator = 0; operation = 0; fresh = true; error = false; }
    void result(double value) {
        if (!std::isfinite(value)) { entry = "Error"; error = true; operation = 0; }
        else { char buffer[64]; std::snprintf(buffer, sizeof(buffer), "%.12g", value); entry = buffer; }
    }
    void press(const std::string& key) {
        if (key == "C") { reset(); return; }
        if (error) reset();
        if (key == "Back") {
            if (!fresh) { entry.pop_back(); if (entry.empty() || entry == "-") entry = "0"; }
        } else if (key == "+/-") {
            if (entry != "0") entry = entry[0] == '-' ? entry.substr(1) : "-" + entry;
        } else if (key == "." || (key.size() == 1 && key[0] >= '0' && key[0] <= '9')) {
            if (fresh) { entry = "0"; fresh = false; }
            if (key == ".") { if (entry.find('.') == std::string::npos) entry += '.'; }
            else if (entry == "0") entry = key;
            else if (entry.size() < 16) entry += key;
        } else {
            double value = std::stod(entry);
            if (operation && !fresh) {
                if (operation == '+') result(accumulator + value);
                if (operation == '-') result(accumulator - value);
                if (operation == '*') result(accumulator * value);
                if (operation == '/') result(value == 0 ? NAN : accumulator / value);
                if (error) { fresh = true; return; }
            }
            accumulator = std::stod(entry);
            operation = key == "=" ? 0 : key[0];
            fresh = true;
        }
    }
}
void CalculatorView::Open() { open = true; focus = true; }
bool CalculatorView::IsOpen() { return open; }
void CalculatorView::Render() {
    if (!open) return;
    ImGui::SetNextWindowPos(ImVec2(350, 90), ImGuiCond_FirstUseEver);
    if (focus) { ImGui::SetNextWindowFocus(); focus = false; }
    if (ImGui::Begin("Calculator", &open, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextDisabled("Standard | operations evaluated left to right");
        ImGui::Separator();
        ImGui::Text("%s", entry.c_str());
        ImGui::TextDisabled("Pending: %c", operation ? operation : ' ');
        const char* keys[] = {"C", "Back", "+/-", "/", "7", "8", "9", "*", "4", "5", "6", "-", "1", "2", "3", "+", "0", ".", "="};
        const float width = ImGui::GetFontSize() * 5;
        for (int i = 0; i < 19; ++i) {
            if (i % 4) ImGui::SameLine();
            if (ImGui::Button(keys[i], ImVec2(i == 18 ? width * 2 + ImGui::GetStyle().ItemSpacing.x : width, ImGui::GetFrameHeight() * 1.4f))) press(keys[i]);
        }
    }
    ImGui::End();
}
