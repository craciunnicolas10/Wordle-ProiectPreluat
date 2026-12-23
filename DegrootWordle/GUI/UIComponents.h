#pragma once

#include "raylib.h"

// Drawing helpers shared by all the windows
namespace UIComponents
{
	void DrawCenteredText(const char* text, Rectangle bounds, Color color);

	// Draws a button and returns true if it was clicked in this frame
	bool DrawButton(const char* text, Rectangle bounds);
}
