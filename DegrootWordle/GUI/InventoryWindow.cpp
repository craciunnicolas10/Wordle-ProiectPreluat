#include "InventoryWindow.h"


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
		std::string itemName = item->GetName();
		std::string imagePath = "Resources/Images/" + itemName + ".png";
		Texture2D texture = LoadTexture(imagePath.c_str());
		itemTextures.push_back(texture);
	} 
    return itemTextures;
}

int InventoryWindow::Open(const std::unique_ptr<IGame>& game)
{
	const char* title = "Inventory";
	Rectangle panelRec = { 0,0,0,0 };
	Rectangle panelContentRec = { 0, 0, 0, 0 };
	Rectangle panelView = { 0, 0, 0, 0 };
	Vector2 panelScroll = { 0, 0 };

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(WindowOptions::screenWidth, WindowOptions::screenHeight, "Inventory");

	Refresh(game.get());

	SetTargetFPS(60);

	bool openInventory = true;

	while (!WindowShouldClose())
	{
		WindowOptions::FullScreen();
		// Update----------------------------------------------------------------------------------------------
		// ------------------------------------------------------------------------------------------------

		WindowOptions::screenWidth = GetScreenWidth();
		WindowOptions::screenHeight = GetScreenHeight();
		WindowOptions::scale = std::min(WindowOptions::screenWidth / 800.0f, WindowOptions::screenHeight / 450.0f);
		WindowOptions::fontSize = (int)(20.0f * WindowOptions::scale);
		GuiSetStyle(DEFAULT, TEXT_SIZE, WindowOptions::fontSize);
		GuiSetStyle(DEFAULT, BACKGROUND_COLOR, ColorToInt(GRAY));
		float panelWidth = std::min(WindowOptions::screenWidth * 0.9f, 700.0f * WindowOptions::scale);
		float panelHeight = std::min(WindowOptions::screenHeight * 0.8f, 400.0f * WindowOptions::scale);
		panelRec = { WindowOptions::screenWidth / 2.0f - panelWidth / 2.0f ,WindowOptions::screenHeight / 2.0f - panelHeight / 2.0f , panelWidth , panelHeight };
		panelContentRec = { 0, 0, panelWidth - 20.0f * WindowOptions::scale , panelHeight };
		Rectangle titleRec = { panelRec.x, panelRec.y - panelHeight / 10.0f - panelHeight / 50.0f, panelWidth, panelHeight / 10.0f + panelHeight / 100.0f };
		Vector2 mouse = GetMousePosition();

		// Draw --------------------------------------------------------------
		// --------------------------------------------------------------------------------

		BeginDrawing();
		ClearBackground(DARKGRAY);
		DrawRectangleRec(titleRec, GRAY);
		DrawRectangleLinesEx(titleRec, std::max(1.0f, WindowOptions::scale), BLACK);
		DrawText(title, (int)(titleRec.x + (titleRec.width / 2) - MeasureText(title, WindowOptions::fontSize) / 2),
			(int)(titleRec.y + (titleRec.height - WindowOptions::fontSize) / 2), WindowOptions::fontSize, WHITE);

		GuiScrollPanel(panelRec, NULL, panelContentRec,
			&panelScroll, &panelView);

		BeginScissorMode(
			(int)panelView.x,
			(int)panelView.y,
			(int)panelView.width,
			(int)panelView.height
		);

		float contentX = (panelRec.x + panelScroll.x);
		float contentY = (panelRec.y + panelScroll.y);

		for (int i = 0; i < 5; i++)
		{
			float saveY = contentY + panelHeight / 50.0f + i * panelHeight / 5.5;
			for (int j = 0; j < 10; j++)
			{
				float saveX = contentX + panelWidth / 50.0f + j * panelWidth / 10.5;
				Rectangle buttonRec = { saveX , saveY, panelWidth / 11 , panelHeight / 6 };
				DrawRectangle(buttonRec.x, buttonRec.y, buttonRec.width, buttonRec.height, LIGHTGRAY);
				DrawRectangleLinesEx(buttonRec, std::max(1.0f, WindowOptions::scale), BLACK);

				int itemIndex = i * 10 + j;
				if (itemIndex < (m_itemTextures.size()))
				{
					Texture2D& itemTexture = m_itemTextures[itemIndex];
					Rectangle sourceRec = { 0, 0, (float)itemTexture.width, (float)itemTexture.height };
					Rectangle destinationRec = { buttonRec.x, buttonRec.y, buttonRec.width, buttonRec.height };
					DrawTexturePro(itemTexture, sourceRec, destinationRec, { 0, 0 }, 0, WHITE);
				}
			}
		}

		EndScissorMode();

		Rectangle button = { WindowOptions::screenWidth - 140.0f * WindowOptions::scale,WindowOptions::screenHeight - 40.0f * WindowOptions::scale,120.0f * WindowOptions::scale,30.0f * WindowOptions::scale };
		bool inventoryHovered = CheckCollisionPointRec(mouse, button);
		DrawRectangleRec(button, inventoryHovered ? DARKGRAY : GRAY);
		DrawRectangleLinesEx(button, std::max(1.0f, WindowOptions::scale), BLACK);
		DrawText("Back", (int)(button.x + (button.width - MeasureText("Back", WindowOptions::fontSize)) / 2.0f),
			(int)(button.y + (button.height - WindowOptions::fontSize) / 2.0f), WindowOptions::fontSize, WHITE);

		if (inventoryHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			openInventory = false;

		EndDrawing();

		if (!openInventory)
		{
			CloseWindow();
           return 1;
		}
	}
	CloseWindow();
	return 0;
}

