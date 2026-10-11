#ifndef TASKBAR_VIEW_H
#define TASKBAR_VIEW_H

class TaskbarView {
public:
    // Renders app windows, the XP taskbar with launchers/clock, and the Start menu.
    // Sets requestExit when "Turn Off Computer" is clicked.
    static void Render(bool& requestExit);
};

#endif
