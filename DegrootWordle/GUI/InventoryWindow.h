#pragma once
#pragma once

#include "raylib.h"
#include "raygui.h"
#include "WindowOptions.h"
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <vector>
#include "Game.h"

using json = nlohmann::json;

class InventoryWindow
{
public:
    int Open(const std::unique_ptr<IGame>& game);
	void Refresh(IGame* game);

private:
    std::vector<Texture2D> LoadInventory();
    IGame* m_game = nullptr;
	std::vector<Texture2D> m_itemTextures;
};

