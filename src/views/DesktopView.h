#ifndef DESKTOP_VIEW_H
#define DESKTOP_VIEW_H

#include <GLFW/glfw3.h>

class DesktopView {
public:
    // Draws a full-window background canvas using the loaded texture
    static void Render(GLuint textureId);
};

#endif