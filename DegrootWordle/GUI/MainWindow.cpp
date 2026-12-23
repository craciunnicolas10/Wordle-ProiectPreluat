#include "MainWindow.h"

#include <algorithm>
#include <cctype>
#include <sstream>

#include "UIComponents.h"

namespace
{
	constexpr int categoryColumns = 5;
	constexpr int maxSuggestions = 8;
	constexpr size_t maxGuessLength = 24;
	constexpr const char* giveUpText = "GIVE UP";
	constexpr Color gold = { 204, 164, 71, 255 };
	constexpr Color muted = { 150, 151, 139, 255 };

	void DrawFullTexture(const Texture2D& texture, Rectangle destination)
	{
		DrawTexturePro(texture, { 0, 0, (float)texture.width, (float)texture.height }, destination, { 0, 0 }, 0, WHITE);
	}

	// Splits "Axe, Hand" into its properties, without the surrounding spaces
	std::vector<std::string> SplitProperties(const std::string& value)
	{
		std::vector<std::string> properties;
		std::stringstream propertyStream(value);
		std::string property;
		while (std::getline(propertyStream, property, ','))
		{
			const size_t first = property.find_first_not_of(' ');
			const size_t last = property.find_last_not_of(' ');
			properties.push_back(first == std::string::npos ? "" : property.substr(first, last - first + 1));
		}
		return properties;
	}
}

void MainWindow::Refresh(IGame* game)
{
	m_game = game;
	m_guesses = m_game->GetGuessedItems();
	m_triesLeft = "Lives Left: " + std::to_string(m_game->GetRemainingTurns());
}

Color MainWindow::GetGuessCellColor(int state)
{
	if (state == IGuessedItem::GuessStatus::YES) return Color{ 61, 133, 69, 255 };
	if (state == IGuessedItem::GuessStatus::INTERMEDIARY) return Color{ 185, 143, 48, 255 };
	return Color{ 142, 59, 54, 255 };
}

void MainWindow::DrawGuessCellText(const std::string& value, Rectangle cell, float scale, Color color)
{
	if (value.empty()) return;
	const float padding = 8.0f * scale;
	const int maxWidth = std::max(1, (int)(cell.width - padding));
	const std::vector<std::string> properties = SplitProperties(value);

	int textSize = std::max(8, (int)(16.0f * scale));
	std::vector<std::string> lines;
	for (; textSize >= 8; textSize--)
	{
		lines.clear();
		std::string line;
		bool fits = true;
		for (const std::string& current : properties)
		{
			std::string candidate = line.empty() ? current : line + ", " + current;
			if (MeasureText(candidate.c_str(), textSize) <= maxWidth)
				line = candidate;
			else if (line.empty())
			{
				fits = false;
				break;
			}
			else
			{
				lines.push_back(line);
				line = current;
			}
		}
		if (fits && !line.empty()) lines.push_back(line);
		if (fits && MeasureText(lines.back().c_str(), textSize) <= maxWidth &&
			(int)lines.size() * textSize <= cell.height - padding)
			break;
	}

	const float lineHeight = (float)textSize;
	const float firstLineY = cell.y + (cell.height - lines.size() * lineHeight) / 2.0f;
	for (size_t i = 0; i < lines.size(); i++)
	{
		const int textWidth = MeasureText(lines[i].c_str(), textSize);
		DrawText(lines[i].c_str(), (int)(cell.x + (cell.width - textWidth) / 2.0f),
			(int)(firstLineY + i * lineHeight), textSize, color);
	}
}

void MainWindow::DrawGuessRow(IGuessedItem& guess, const std::unordered_map<std::string, Texture2D>& textures,
	Rectangle imageCell, float categoryWidth, float gap, float scale)
{
	DrawRectangleRec(imageCell, Color{ 13, 14, 13, 255 });
	DrawRectangleLinesEx(imageCell, std::max(1.0f, scale), gold);
	if (!guess.GetName().empty())
	{
		DrawFullTexture(textures.at(guess.GetName()), { imageCell.x + 1.0f * scale, imageCell.y + 1.0f * scale,
			imageCell.width - 2.0f * scale, imageCell.height - 2.0f * scale });
	}

	const auto categories = guess.GetCategories();
	const auto statuses = guess.GetGuessedCategoriesStatus();
	const float firstCategoryX = imageCell.x - 1.0f * scale + imageCell.width + gap;
	for (int i = 0; i < categoryColumns; i++)
	{
		const Rectangle categoryCell = { firstCategoryX + i * (categoryWidth + gap), imageCell.y, categoryWidth, imageCell.height };
		DrawRectangleRec(categoryCell, GetGuessCellColor(statuses[i]));
		DrawRectangleLinesEx(categoryCell, std::max(1.0f, scale), gold);
		DrawGuessCellText(categories[i], categoryCell, scale, RAYWHITE);
	}
}

void MainWindow::DrawGuessPanel(const std::unordered_map<std::string, Texture2D>& textures, Rectangle panelRec, Vector2* panelScroll,
	const std::vector<std::string>& categoryNames, float scale, const Texture2D& background)
{
	const float headerHeight = 32.0f * scale;
	const float rowHeight = 90.0f * scale;
	const float gap = 8.0f * scale;
	const float imageWidth = 120.0f * scale;
	const Rectangle headerRec = { panelRec.x, panelRec.y, panelRec.width, headerHeight };
	const Rectangle scrollRec = { panelRec.x, panelRec.y + headerHeight, panelRec.width, panelRec.height - headerHeight };
	const Rectangle contentRec = { 0, 0, panelRec.width - 4.0f * scale, m_guesses.size() * (rowHeight + gap) };
	const float categoryWidth = (contentRec.width - imageWidth - categoryColumns * gap) / categoryColumns;
	Rectangle panelView = { 0, 0, 0, 0 };

	DrawRectangleRec(headerRec, Color{ 8, 12, 12, 245 });
	DrawRectangleLinesEx(headerRec, std::max(1.0f, scale), gold);
	DrawGuessCellText("Image", { headerRec.x, headerRec.y, imageWidth, headerHeight }, scale, RAYWHITE);
	for (int i = 0; i < categoryColumns; i++)
	{
		const Rectangle headerCell = { headerRec.x + imageWidth + i * (categoryWidth + gap), headerRec.y, categoryWidth, headerHeight };
		DrawGuessCellText(categoryNames[i], headerCell, scale, RAYWHITE);
	}

	GuiScrollPanel(scrollRec, NULL, contentRec, panelScroll, &panelView);
	DrawFullTexture(background, scrollRec);

	BeginScissorMode((int)panelView.x, (int)panelView.y, (int)panelView.width, (int)panelView.height);
	Rectangle imageCell = { scrollRec.x + panelScroll->x + 1.0f * scale, scrollRec.y + 5.0f * scale + panelScroll->y, imageWidth, rowHeight };
	// The most recent guess is shown first
	for (auto guess = m_guesses.rbegin(); guess != m_guesses.rend(); ++guess)
	{
		DrawGuessRow(**guess, textures, imageCell, categoryWidth, gap, scale);
		imageCell.y += rowHeight + gap;
	}
	EndScissorMode();
}

bool MainWindow::IsInsideRectangle(Vector2 point, Rectangle rectangle)
{
	return point.x >= rectangle.x && point.x <= rectangle.x + rectangle.width &&
		point.y >= rectangle.y && point.y <= rectangle.y + rectangle.height;
}

std::string MainWindow::ToLower(std::string value)
{
	std::transform(value.begin(), value.end(), value.begin(),
		[](unsigned char character) { return (char)std::tolower(character); });
	return value;
}

std::vector<std::string> MainWindow::FindItemSuggestions(const std::unordered_map<std::string, std::shared_ptr<IItem>>& items, const std::string& text,
	const std::vector<std::shared_ptr<IGuessedItem>>& guesses)
{
	if (text.empty()) return {};

	std::string lowerText = ToLower(text);
	std::vector<std::string> suggestions;
	for (const auto& [name, item] : items)
	{
		const bool alreadyGuessed = std::any_of(guesses.begin(), guesses.end(), [&name](const auto& guessed)
			{ return guessed->GetName() == name; });
		if (ToLower(name).find(lowerText) != std::string::npos && !alreadyGuessed)
			suggestions.push_back(name);
	}
	return suggestions;
}

void MainWindow::TryGuess(const std::unique_ptr<IGame>& game)
{
	game->GuessItem(m_guess);
	if (game->GetStatus() == IGame::WON)
	{
		m_message = "Item guessed";
		m_gameOver = true;
	}
	else if (game->GetStatus() == IGame::LOST || game->GetRemainingTurns() <= 0)
	{
		m_message = "No more turns";
		m_gameOver = true;
	}
	else m_message = "That is not the correct item";
	m_guess.clear();
}

int MainWindow::DrawItemSuggestions(const std::vector<std::string>& suggestions, Rectangle input, Vector2 mouse, float scale,
	const std::unordered_map<std::string, Texture2D>& textures)
{
	const float rowHeight = 30.0f * scale;
	const int suggestionCount = std::min((int)suggestions.size(), maxSuggestions);
	int selectedSuggestion = -1;

	for (int i = 0; i < suggestionCount; i++)
	{
		const Rectangle suggestionRec = { input.x, input.y + input.height + i * rowHeight, input.width, rowHeight };
		const bool hovered = IsInsideRectangle(mouse, suggestionRec);
		DrawRectangleRec(suggestionRec, hovered ? Color{ 55, 62, 58, 255 } : Color{ 17, 20, 19, 255 });
		DrawRectangleLinesEx(suggestionRec, std::max(1.0f, scale), gold);
		DrawText(suggestions[i].c_str(),
			(int)(suggestionRec.x + 12.0f * scale),
			(int)(suggestionRec.y + 6.0f * scale),
			(int)(16.0f * scale), WHITE);
		DrawFullTexture(textures.at(suggestions[i]),
			{ suggestionRec.x + suggestionRec.width - rowHeight, suggestionRec.y, rowHeight, rowHeight });

		if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			selectedSuggestion = i;
	}
	return selectedSuggestion;
}

std::unordered_map<std::string, Texture2D> MainWindow::LoadItemTextures(
	const std::unordered_map<std::string, std::shared_ptr<IItem>>& items)
{
	std::unordered_map<std::string, Texture2D> textures;
	for (const auto& [name, item] : items)
	{
		const std::string imagePath = "Resources/Images/" + name + ".png";
		textures.insert({ name, LoadTexture(imagePath.c_str()) });
	}
	return textures;
}

MainWindow::Layout MainWindow::ComputeLayout()
{
	const float scale = WindowOptions::scale;
	const int fontSize = WindowOptions::fontSize;
	const int screenWidth = WindowOptions::screenWidth;
	const float cardWidth = std::min(screenWidth * 0.55f, 320.0f * scale);
	const float cardHeight = 100.0f * scale;
	const float inputWidth = 300.0f * scale;
	const float inputHeight = 44.0f * scale;
	const float buttonWidth = 120.0f * scale;
	const float buttonHeight = 30.0f * scale;
	const float giveUpWidth = (float)MeasureText(giveUpText, fontSize);

	Layout layout;
	layout.card = { screenWidth / 2.0f - cardWidth / 2.0f, 5.0f * scale, cardWidth, cardHeight };
	layout.input = { layout.card.x + cardWidth - cardWidth / 2.0f - inputWidth / 2.0f,
		layout.card.y + cardHeight + 35.0f * scale, inputWidth, inputHeight };
	layout.giveUp = { screenWidth / 2 - giveUpWidth / 2.0f, layout.card.y + cardHeight + 10.0f * scale,
		giveUpWidth, 20.0f * scale };

	const float guessesY = layout.input.y + inputHeight + 20.0f * scale;
	layout.guesses = { 40.0f * scale, guessesY, screenWidth - 80.0f * scale,
		std::max(80.0f * scale, WindowOptions::screenHeight - guessesY - 10.0f * scale) };

	layout.restartButton = { 20.0f * scale, 10.0f * scale, buttonWidth, buttonHeight };
	layout.inventoryButton = { screenWidth - 140.0f * scale, 10.0f * scale, buttonWidth, buttonHeight };
	layout.hintButton = { 20.0f * scale, layout.restartButton.y + buttonHeight + 15.0f * scale, buttonWidth, buttonHeight };
	return layout;
}

void MainWindow::HandleKeyboard(const std::unique_ptr<IGame>& game)
{
	int character;
	while ((character = GetCharPressed()) > 0)
	{
		if (std::isalpha(character) && m_guess.size() < maxGuessLength)
			m_guess += (char)std::toupper(character);
	}
	if (IsKeyPressed(KEY_BACKSPACE) && !m_guess.empty()) m_guess.pop_back();
	if (IsKeyPressed(KEY_ENTER) && !m_guess.empty())
		TryGuess(game);
}

void MainWindow::HandleMouse(const std::unique_ptr<IGame>& game, const Layout& layout, Vector2 mouse)
{
	const bool overInput = IsInsideRectangle(mouse, layout.input);
	const bool overGiveUp = IsInsideRectangle(mouse, layout.giveUp);

	if (!m_gameOver && overInput)
		SetMouseCursor(MOUSE_CURSOR_IBEAM);

	if (overGiveUp)
	{
		SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
		if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			m_guess.clear();
			m_message = "Give up? The item was " + game->GetMainItem()->GetName();
			m_gameOver = true;
		}
	}

	if (!overGiveUp && !overInput)
		SetMouseCursor(MOUSE_CURSOR_DEFAULT);
}

void MainWindow::DrawHeader(const Layout& layout)
{
	const char* title = "Wordle";
	const float scale = WindowOptions::scale;
	const int fontSize = WindowOptions::fontSize;
	const int messageFontSize = (int)(fontSize / 1.25f);
	const Rectangle& card = layout.card;
	const Rectangle& input = layout.input;

	DrawRectangleRec(card, Fade(Color{ 8, 14, 14, 255 }, 0.94f));
	DrawRectangleLinesEx(card, std::max(1.0f, scale), gold);
	DrawText(title, (int)(card.x + card.width / 2 - MeasureText(title, fontSize) / 2),
		(int)(card.y + 21.0f * scale), fontSize, WHITE);
	DrawText(m_message.c_str(), WindowOptions::screenWidth / 2 - MeasureText(m_message.c_str(), messageFontSize) / 2,
		(int)(card.y + card.height / 1.5f), messageFontSize, WHITE);
	DrawText(giveUpText, (int)layout.giveUp.x, (int)layout.giveUp.y, fontSize, RED);

	DrawRectangleRec(input, Color{ 17, 20, 19, 245 });
	DrawRectangleLinesEx(input, std::max(1.0f, scale), gold);
	DrawText(m_guess.empty() ? "Name a item..." : m_guess.c_str(),
		(int)(input.x + 14.0f * scale), (int)(input.y + 10.0f * scale),
		(int)(17.0f * scale), m_guess.empty() ? muted : WHITE);
}

bool MainWindow::DrawControls(const std::unique_ptr<IGame>& game, const Layout& layout)
{
	const float scale = WindowOptions::scale;
	const int fontSize = WindowOptions::fontSize;
	const Rectangle& hintButton = layout.hintButton;

	if (UIComponents::DrawButton("Restart", layout.restartButton))
	{
		m_gameOver = false;
		game->StartGame();
		m_hint.clear();
	}

	const bool openInventory = UIComponents::DrawButton("Inventory", layout.inventoryButton);

	if (UIComponents::DrawButton("Hint", hintButton) && !game->GetHintWasUsed())
		m_hint = game->StartSpecialEvent();

	if (!m_hint.empty())
	{
		const Rectangle hintText = { hintButton.x, hintButton.y + 40.0f * scale, hintButton.width, hintButton.height };
		UIComponents::DrawCenteredText(m_hint.c_str(), hintText, WHITE);
	}

	DrawText(m_triesLeft.c_str(),
		(int)(WindowOptions::screenWidth - 25.0f * scale - MeasureText(m_triesLeft.c_str(), fontSize)),
		(int)(hintButton.y + (hintButton.height - fontSize) / 2.0f), fontSize, WHITE);

	return openInventory;
}

bool MainWindow::Open(const std::unique_ptr<IGame>& game)
{
	Vector2 guessScroll = { 0, 0 };

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	GuiSetStyle(LISTVIEW, BORDER_WIDTH, 0);
	GuiSetStyle(SCROLLBAR, BORDER_WIDTH, 0);
	InitWindow(WindowOptions::screenWidth, WindowOptions::screenHeight, "Wordle");

	Texture2D background = LoadTexture("Resources/Images/Main Background.png");
	const Texture2D guessBackground = LoadTexture("Resources/Images/GuessBackground.png");

	Refresh(game.get());
	SetTargetFPS(60);

	const auto items = game->GetItems();
	const auto itemTextures = LoadItemTextures(items);
	const std::vector<std::string> categories = game->GetCategories();

	bool openInventory = false;
	while (!openInventory && !WindowShouldClose())
	{
		// Update
		WindowOptions::Update();
		background.width = WindowOptions::screenWidth;
		background.height = WindowOptions::screenHeight;

		const float scale = WindowOptions::scale;
		const Layout layout = ComputeLayout();
		const Vector2 mouse = GetMousePosition();
		const std::vector<std::string> suggestions = FindItemSuggestions(items, m_guess, m_guesses);

		if (!m_gameOver)
			HandleKeyboard(game);
		HandleMouse(game, layout, mouse);

		// Draw
		BeginDrawing();
		DrawTexture(background, 0, 0, WHITE);
		DrawHeader(layout);
		DrawGuessPanel(itemTextures, layout.guesses, &guessScroll, categories, scale, guessBackground);

		if (!m_gameOver && !m_guess.empty())
		{
			const int selectedSuggestion = DrawItemSuggestions(suggestions, layout.input, mouse, scale, itemTextures);
			if (selectedSuggestion >= 0)
			{
				m_guess = suggestions[selectedSuggestion];
				TryGuess(game);
			}
		}

		openInventory = DrawControls(game, layout);
		EndDrawing();
	}
	CloseWindow();
	return openInventory;
}
