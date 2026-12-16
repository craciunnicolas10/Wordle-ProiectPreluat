#include "WindowOptions.h"

int WindowOptions::fontSize = 20;
int WindowOptions::screenWidth = 800;
int WindowOptions::screenHeight = 450;
float WindowOptions::scale = 1.0f;

void WindowOptions::FullScreen()
{
    if (IsKeyPressed(KEY_ENTER) && (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT)))
        ToggleFullscreen();
}
