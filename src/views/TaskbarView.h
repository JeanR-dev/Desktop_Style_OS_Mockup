#ifndef TASKBAR_VIEW_H
#define TASKBAR_VIEW_H

class TaskbarView {
public:
    // Draws a Windows XP style taskbar (Start button, tray clock) and the static Start menu.
    // Sets requestExit when "Turn Off Computer" is clicked.
    static void Render(bool& requestExit);
};

#endif
