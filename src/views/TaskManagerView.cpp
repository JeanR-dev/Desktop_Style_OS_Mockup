#include "TaskManagerView.h"
#include "NotepadView.h"
#include "CalculatorView.h"
#include "PaintView.h"
#include "imgui.h"
#include <cfloat>

namespace {
    bool open = false, focus = false;
    struct Process { const char* name; int pid; float cpu; float memory; };
    const Process processes[] = {
        {"System", 4, 1.2f, 12.0f},
        {"desktop.exe", 120, 2.4f, 48.5f},
        {"explorer.exe", 248, 0.8f, 32.0f},
        {"taskmgr.exe", 512, 0.6f, 18.2f},
        {"notepad.exe", 620, 0.1f, 8.4f},
        {"calc.exe", 640, 0.1f, 6.2f},
        {"paint.exe", 660, 0.5f, 24.0f},
    };
}
void TaskManagerView::Open() { open = true; focus = true; }
bool TaskManagerView::IsOpen() { return open; }
void TaskManagerView::Render() {
    if (!open) return;
    const float fs = ImGui::GetFontSize();
    ImGui::SetNextWindowSize(ImVec2(fs * 44, fs * 29), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowPos(ImVec2(220, 110), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(fs * 30, fs * 16), ImVec2(FLT_MAX, FLT_MAX));
    if (focus) { ImGui::SetNextWindowFocus(); focus = false; }
    if (ImGui::Begin("Windows Task Manager", &open)) {
        ImGui::TextDisabled("Simulated processes - dummy CPU and memory values");
        if (ImGui::BeginTabBar("TaskManagerTabs")) {
            if (ImGui::BeginTabItem("Processes")) {
                int count = 0;
                float cpu = 0, memory = 0;
                const ImGuiTableFlags flags = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
                    ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY;
                if (ImGui::BeginTable("Processes", 4, flags, ImVec2(0, ImGui::GetContentRegionAvail().y - ImGui::GetFrameHeightWithSpacing()))) {
                    ImGui::TableSetupColumn("Image Name", ImGuiTableColumnFlags_WidthStretch, 2.0f);
                    ImGui::TableSetupColumn("PID");
                    ImGui::TableSetupColumn("CPU (%)");
                    ImGui::TableSetupColumn("Memory (MB)");
                    ImGui::TableSetupScrollFreeze(0, 1);
                    ImGui::TableHeadersRow();
                    for (const Process& p : processes) {
                        if (p.pid == 620 && !NotepadView::IsOpen()) continue;
                        if (p.pid == 640 && !CalculatorView::IsOpen()) continue;
                        if (p.pid == 660 && !PaintView::IsOpen()) continue;
                        ++count; cpu += p.cpu; memory += p.memory;
                        ImGui::TableNextRow();
                        ImGui::TableSetColumnIndex(0); ImGui::TextUnformatted(p.name);
                        ImGui::TableSetColumnIndex(1); ImGui::Text("%d", p.pid);
                        ImGui::TableSetColumnIndex(2); ImGui::Text("%.1f", p.cpu);
                        ImGui::TableSetColumnIndex(3); ImGui::Text("%.1f", p.memory);
                    }
                    ImGui::EndTable();
                }
                ImGui::Text("Processes: %d  |  CPU: %.1f%%  |  Memory: %.1f MB", count, cpu, memory);
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }
    ImGui::End();
}
