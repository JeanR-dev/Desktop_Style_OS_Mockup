#pragma once

class BiosView
{
public:
    // Returns true once the BIOS screen has finished.
    static bool Render(float elapsed, float duration);
};