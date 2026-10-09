#include "DesktopView.h"
#include "imgui.h"

void DesktopView::Render(GLuint textureId) {
    ImGuiViewport* viewport = ImGui::GetMainViewport();

    // Force the canvas window to track the entire application window
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    //ImGui::SetNextWindowViewport(viewport->ID);

    // Disable chrome, user manipulation, and focus stealing
    ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoDecoration 
                                 | ImGuiWindowFlags_NoMove 
                                 | ImGuiWindowFlags_NoResize 
                                 | ImGuiWindowFlags_NoSavedSettings 
                                 | ImGuiWindowFlags_NoBringToFrontOnFocus
                                 | ImGuiWindowFlags_NoBackground;

    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
    ImGui::Begin("DesktopBaseLayer", nullptr, windowFlags);

    // Render image
    ImGui::Image((ImTextureID)(intptr_t)textureId, viewport->WorkSize);

    ImGui::End();
    ImGui::PopStyleVar();
}