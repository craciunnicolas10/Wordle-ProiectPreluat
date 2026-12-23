#pragma once

#include "raylib.h"

class WindowOptions
{
public:
    static int fontSize;
    static int screenWidth;
    static int screenHeight;
    static float scale;

    static void FullScreen();

    // Recomputes the sizes that depend on the window; called once per frame
    static void Update();
};
