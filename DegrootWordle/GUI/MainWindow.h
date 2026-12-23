#pragma once

#include "raylib.h"
#include "raygui.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include "Game.h"
#include "WindowOptions.h"


class MainWindow
{
	friend class MainWindowTestAccess;

public:
	// Returns true if the inventory was requested, false if the window was closed
	bool Open(const std::unique_ptr<IGame>& game);
	void Refresh(IGame* game);

private:
	// Position of every element for the current window size
	struct Layout
	{
		Rectangle card;
		Rectangle input;
		Rectangle giveUp;
		Rectangle guesses;
		Rectangle restartButton;
		Rectangle inventoryButton;
		Rectangle hintButton;
	};

	static Layout ComputeLayout();
	static std::unordered_map<std::string, Texture2D> LoadItemTextures(
		const std::unordered_map<std::string, std::shared_ptr<IItem>>& items);

	void HandleKeyboard(const std::unique_ptr<IGame>& game);
	void HandleMouse(const std::unique_ptr<IGame>& game, const Layout& layout, Vector2 mouse);
	void DrawHeader(const Layout& layout);
	// Draws the buttons and returns true if the inventory was requested
	bool DrawControls(const std::unique_ptr<IGame>& game, const Layout& layout);

	Color GetGuessCellColor(int state);
	void DrawGuessCellText(const std::string& value, Rectangle cell, float scale, Color color);
	void DrawGuessRow(IGuessedItem& guess, const std::unordered_map<std::string, Texture2D>& textures,
		Rectangle imageCell, float categoryWidth, float gap, float scale);
	void DrawGuessPanel(const std::unordered_map<std::string, Texture2D>& textures, Rectangle panelRec, Vector2* panelScroll,
		const std::vector<std::string>& categoryNames, float scale, const Texture2D& background);
	int DrawItemSuggestions(const std::vector<std::string>& suggestions, Rectangle input, Vector2 mouse, float scale, 
		const std::unordered_map<std::string, Texture2D>& textures);

	bool IsInsideRectangle(Vector2 point, Rectangle rectangle);
	std::string ToLower(std::string value);
	std::vector<std::string> FindItemSuggestions(
		const std::unordered_map<std::string, std::shared_ptr<IItem>>& items, const std::string& text,
		const std::vector<std::shared_ptr<IGuessedItem>>& guesses);
	void TryGuess(const std::unique_ptr<IGame>& game);

	std::vector<std::shared_ptr<IGuessedItem>> m_guesses;
	std::string m_triesLeft;
	std::string m_guess;
	std::string m_message = "Guess any item to start!";
	std::string m_hint;
	bool m_gameOver = false;
	IGame* m_game = nullptr;
};
