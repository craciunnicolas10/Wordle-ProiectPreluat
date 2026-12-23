#include "WindowOptions.h"

#include <algorithm>

#include "raygui.h"

int WindowOptions::fontSize = 20;
int WindowOptions::screenWidth = 800;
int WindowOptions::screenHeight = 450;
float WindowOptions::scale = 1.0f;

void WindowOptions::FullScreen()
{
    if (IsKeyPressed(KEY_ENTER) && (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT)))
        ToggleFullscreen();
}

void WindowOptions::Update()
{
    FullScreen();
    screenWidth = GetScreenWidth();
    screenHeight = GetScreenHeight();
    scale = std::min(screenWidth / 800.0f, screenHeight / 450.0f);
    fontSize = (int)(20.0f * scale);
    GuiSetStyle(DEFAULT, TEXT_SIZE, fontSize);
}
