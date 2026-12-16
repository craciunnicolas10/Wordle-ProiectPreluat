#pragma once
#pragma once

#include "raylib.h"
#include "raygui.h"
#include "IListener.h"
#include <algorithm>
#include <array>
#include <cctype>
#include <nlohmann/json.hpp>
#include <string>
#include <sstream>
#include <vector>
#include "Game.h"
#include "WindowOptions.h"


class MainWindow
{
	friend class MainWindowTestAccess;

public:
	int Open(const std::unique_ptr<IGame>& game);
    void Refresh(IGame* game);

private:
	Color GetGuessCellColor(int state);
	void DrawGuessCellText(const std::string& value, Rectangle cell, float scale, Color color);
	void DrawGuessPanel(const std::unordered_map<std::string, Texture2D>& textures, Rectangle panelRec, Vector2* panelScroll,
		const std::vector<std::string>& categoryNames, float scale,Texture2D& background);
	int DrawItemSuggestions(const std::vector<std::string>& suggestions, Rectangle input, Vector2 mouse, float scale, 
		const std::unordered_map<std::string, Texture2D>& textures);

	bool IsInsideRectangle(Vector2 point, Rectangle rectangle);
	std::string ToLower(std::string value);
	std::vector<std::string> FindItemSuggestions(
		const std::unordered_map<std::string, std::shared_ptr<IItem>>& items, const std::string& text,
		const std::vector<std::shared_ptr<IGuessedItem>>& guesses);
	void TryGuess(const std::unique_ptr<IGame>& game, std::string& guess);

	std::vector<std::shared_ptr<IGuessedItem>> m_guesses;
	std::string triesLeft;
	std::string guess;
	std::string message = "Guess any item to start!";
	std::string hint;
	bool gameOver = false;
	IGame* m_game = nullptr;
};
