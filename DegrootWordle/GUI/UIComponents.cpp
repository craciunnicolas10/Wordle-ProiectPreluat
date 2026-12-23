#include "UIComponents.h"

#include <algorithm>

#include "WindowOptions.h"

void UIComponents::DrawCenteredText(const char* text, Rectangle bounds, Color color)
{
	const int fontSize = WindowOptions::fontSize;
	DrawText(text,
		(int)(bounds.x + (bounds.width - MeasureText(text, fontSize)) / 2.0f),
		(int)(bounds.y + (bounds.height - fontSize) / 2.0f), fontSize, color);
}

bool UIComponents::DrawButton(const char* text, Rectangle bounds)
{
	const bool hovered = CheckCollisionPointRec(GetMousePosition(), bounds);
	DrawRectangleRec(bounds, hovered ? DARKGRAY : GRAY);
	DrawRectangleLinesEx(bounds, std::max(1.0f, WindowOptions::scale), BLACK);
	DrawCenteredText(text, bounds, WHITE);
	return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
