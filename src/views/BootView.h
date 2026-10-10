#pragma once

class BootView
{
public:
    // Returns true once the boot sequence has finished.
    static bool Render(float elapsed, float duration);
};