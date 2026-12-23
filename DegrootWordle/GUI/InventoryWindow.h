#pragma once

#include "raylib.h"
#include "raygui.h"
#include "WindowOptions.h"
#include <memory>
#include <vector>
#include "Game.h"

class InventoryWindow
{
public:
	// Returns true if the user went back, false if the window was closed
	bool Open(const std::unique_ptr<IGame>& game);
	void Refresh(IGame* game);

private:
	std::vector<Texture2D> LoadInventory();
	void DrawTitle(Rectangle panel);
	void DrawItemGrid(Rectangle panel, Vector2 scroll);

	IGame* m_game = nullptr;
	std::vector<Texture2D> m_itemTextures;
};
