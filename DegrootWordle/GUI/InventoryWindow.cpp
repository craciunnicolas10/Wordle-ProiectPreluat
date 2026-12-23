#include "InventoryWindow.h"

#include <algorithm>

#include "UIComponents.h"

namespace
{
	constexpr int gridRows = 5;
	constexpr int gridColumns = 10;
}

void InventoryWindow::Refresh(IGame* game)
{
	m_game = game;
	m_itemTextures = LoadInventory();
}

std::vector<Texture2D> InventoryWindow::LoadInventory()
{
	std::vector<Texture2D> itemTextures;
	for (const auto& item : m_game->GetPlayer()->GetHistory()->GetItems())
	{
		const std::string imagePath = "Resources/Images/" + item->GetName() + ".png";
		itemTextures.push_back(LoadTexture(imagePath.c_str()));
	}
	return itemTextures;
}

void InventoryWindow::DrawTitle(Rectangle panel)
{
	const char* title = "Inventory";
	const int fontSize = WindowOptions::fontSize;
	const Rectangle titleRec = { panel.x, panel.y - panel.height / 10.0f - panel.height / 50.0f,
		panel.width, panel.height / 10.0f + panel.height / 100.0f };

	DrawRectangleRec(titleRec, GRAY);
	DrawRectangleLinesEx(titleRec, std::max(1.0f, WindowOptions::scale), BLACK);
	DrawText(title, (int)(titleRec.x + (titleRec.width / 2) - MeasureText(title, fontSize) / 2),
		(int)(titleRec.y + (titleRec.height - fontSize) / 2), fontSize, WHITE);
}

void InventoryWindow::DrawItemGrid(Rectangle panel, Vector2 scroll)
{
	const float contentX = panel.x + scroll.x;
	const float contentY = panel.y + scroll.y;

	for (int row = 0; row < gridRows; row++)
	{
		const float cellY = (float)(contentY + panel.height / 50.0f + row * panel.height / 5.5);
		for (int column = 0; column < gridColumns; column++)
		{
			const float cellX = (float)(contentX + panel.width / 50.0f + column * panel.width / 10.5);
			const Rectangle cell = { cellX, cellY, panel.width / 11, panel.height / 6 };
			DrawRectangle((int)cell.x, (int)cell.y, (int)cell.width, (int)cell.height, LIGHTGRAY);
			DrawRectangleLinesEx(cell, std::max(1.0f, WindowOptions::scale), BLACK);

			const size_t itemIndex = row * gridColumns + column;
			if (itemIndex < m_itemTextures.size())
			{
				const Texture2D& texture = m_itemTextures[itemIndex];
				DrawTexturePro(texture, { 0, 0, (float)texture.width, (float)texture.height },
					cell, { 0, 0 }, 0, WHITE);
			}
		}
	}
}

bool InventoryWindow::Open(const std::unique_ptr<IGame>& game)
{
	Rectangle panelView = { 0, 0, 0, 0 };
	Vector2 panelScroll = { 0, 0 };

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(WindowOptions::screenWidth, WindowOptions::screenHeight, "Inventory");

	Refresh(game.get());

	SetTargetFPS(60);

	bool goBack = false;
	while (!goBack && !WindowShouldClose())
	{
		// Update
		WindowOptions::Update();
		GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(GRAY));

		const float scale = WindowOptions::scale;
		const float screenWidth = (float)WindowOptions::screenWidth;
		const float screenHeight = (float)WindowOptions::screenHeight;
		const float panelWidth = std::min(screenWidth * 0.9f, 700.0f * scale);
		const float panelHeight = std::min(screenHeight * 0.8f, 400.0f * scale);
		const Rectangle panel = { screenWidth / 2.0f - panelWidth / 2.0f, screenHeight / 2.0f - panelHeight / 2.0f,
			panelWidth, panelHeight };
		const Rectangle panelContent = { 0, 0, panelWidth - 20.0f * scale, panelHeight };
		const Rectangle backButton = { screenWidth - 140.0f * scale, screenHeight - 40.0f * scale,
			120.0f * scale, 30.0f * scale };

		// Draw
		BeginDrawing();
		ClearBackground(DARKGRAY);
		DrawTitle(panel);

		GuiScrollPanel(panel, NULL, panelContent, &panelScroll, &panelView);
		BeginScissorMode((int)panelView.x, (int)panelView.y, (int)panelView.width, (int)panelView.height);
		DrawItemGrid(panel, panelScroll);
		EndScissorMode();

		goBack = UIComponents::DrawButton("Back", backButton);
		EndDrawing();
	}
	CloseWindow();
	return goBack;
}
