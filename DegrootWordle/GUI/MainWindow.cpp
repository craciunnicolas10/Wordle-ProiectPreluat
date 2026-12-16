#include "MainWindow.h"

void MainWindow::Refresh(IGame* game)
{
	m_game = game;
	m_guesses = m_game->GetGuessedItems();
	triesLeft = "Lives Left: " + std::to_string(m_game->GetRemainingTurns());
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
	std::vector<std::string> properties;
	std::stringstream propertyStream(value);
	std::string property;
	while (std::getline(propertyStream, property, ','))
	{
		const size_t first = property.find_first_not_of(' ');
		const size_t last = property.find_last_not_of(' ');
		properties.push_back(first == std::string::npos ? "" : property.substr(first, last - first + 1));
	}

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

void MainWindow::DrawGuessPanel(const std::unordered_map<std::string,Texture2D>& textures, Rectangle panelRec, Vector2* panelScroll,
	const std::vector<std::string>& categoryNames, float scale,Texture2D& background)
{
	const float headerHeight = 32.0f * scale;
	const float rowHeight = 90.0f * scale;
	const float gap = 8.0f * scale;
	Rectangle headerRec = { panelRec.x, panelRec.y, panelRec.width, headerHeight };
	Rectangle scrollRec = { panelRec.x, panelRec.y + headerHeight, panelRec.width, panelRec.height - headerHeight };
    Rectangle contentRec = { 0, 0, panelRec.width - 4.0f * scale, m_guesses.size() * (rowHeight + gap) };
	Rectangle panelView = { 0, 0, 0, 0 };
	float imageWidth = 120.0f * scale;
	float categoryWidth = (contentRec.width - imageWidth - 5.0f * gap) / 5.0f;

	DrawRectangleRec(headerRec, Color{ 8, 12, 12, 245 });
	DrawRectangleLinesEx(headerRec, std::max(1.0f, scale), Color{ 204, 164, 71, 255 });
	DrawGuessCellText("Image", { headerRec.x, headerRec.y, imageWidth, headerHeight }, scale, RAYWHITE);
	for (int i = 0; i < 5; i++)
	{
		Rectangle headerCell = {
			headerRec.x + imageWidth + i * (categoryWidth + gap),
			headerRec.y,
			categoryWidth,
			headerHeight
		};
		DrawGuessCellText(categoryNames[i], headerCell, scale, RAYWHITE);
	}

	int previousListBorder = GuiGetStyle(LISTVIEW, BORDER_WIDTH);
	GuiScrollPanel(scrollRec, NULL, contentRec, panelScroll, &panelView);

	Rectangle backgroundSource = { 0, 0, background.width, background.height };
	Rectangle backgroundDestination = { panelRec.x, panelRec.y + headerHeight, panelRec.width, panelRec.height - headerHeight };
	DrawTexturePro(background, backgroundSource, backgroundDestination, { 0, 0 }, 0, WHITE);

	BeginScissorMode((int)panelView.x, (int)panelView.y, (int)panelView.width, (int)panelView.height);
	float rowY = scrollRec.y + 5.0f * scale + panelScroll->y;
	for (auto guess = m_guesses.rbegin();guess != m_guesses.rend(); guess++)
	{
		Rectangle imageCell = { scrollRec.x + panelScroll->x + 1.0f * scale, rowY, imageWidth, rowHeight };
		DrawRectangleRec(imageCell, Color{ 13, 14, 13, 255 });
		DrawRectangleLinesEx(imageCell, std::max(1.0f, scale), Color{ 204, 164, 71, 255 });
		if (guess->get()->GetName() != "")
		{
			Texture2D image = textures.at(guess->get()->GetName());
			Rectangle source = { 0, 0, image.width, image.height};
			Rectangle destination = { imageCell.x +1.0f*scale, imageCell.y +1.0f * scale , imageCell.width - 2.0f * scale, imageCell.height - 2.0f * scale };
			DrawTexturePro(image, source, destination, { 0, 0 }, 0, WHITE);
		}

		for (int i = 0; i < 5; i++)
		{
			Rectangle categoryCell = {
				scrollRec.x + panelScroll->x + imageWidth + gap + i * (categoryWidth + gap),
				rowY,
				categoryWidth,
				rowHeight
			};
			DrawRectangleRec(categoryCell, GetGuessCellColor(guess->get()->GetGuessedCategoriesStatus()[i]));
			DrawRectangleLinesEx(categoryCell, std::max(1.0f, scale), Color{ 204, 164, 71, 255 });
			DrawGuessCellText(guess->get()->GetCategories()[i], categoryCell, scale, RAYWHITE);
		}
		rowY += rowHeight + gap;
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
        bool alreadyGuessed = std::any_of(guesses.begin(), guesses.end(), [&name](const auto& guessed)
			{ return guessed->GetName() == name; });
		if (ToLower(name).find(lowerText) != std::string::npos && !alreadyGuessed)
			suggestions.push_back(name);
	}
	return suggestions;
}

void MainWindow::TryGuess(const std::unique_ptr<IGame>& game,std::string& guess)
{
	game->GuessItem(guess);
	if (game->GetStatus() == IGame::WON)
	{
		message = "Item guessed";
		gameOver = true;
	}
	else if (game->GetStatus() == IGame::LOST || game->GetRemainingTurns() <= 0)
	{
		message = "No more turns";
		gameOver = true;
	}
	else message = "That is not the correct item";
	guess.clear();
}

int MainWindow::DrawItemSuggestions(const std::vector<std::string>& suggestions, Rectangle input, Vector2 mouse, float scale , 
	const std::unordered_map<std::string, Texture2D>& textures)
{
	const float rowHeight = 30.0f * scale;
	const int maxSuggestions = 8;
	int suggestionCount = std::min((int)suggestions.size(), maxSuggestions);
	int selectedSuggestion = -1;

	for (int i = 0; i < suggestionCount; i++)
	{
		Rectangle suggestionRec = {
			input.x,
			input.y + input.height + i * rowHeight,
			input.width,
			rowHeight
		};
		bool hovered = IsInsideRectangle(mouse, suggestionRec);
		DrawRectangleRec(suggestionRec, hovered ? Color{ 55, 62, 58, 255 } : Color{ 17, 20, 19, 255 });
		DrawRectangleLinesEx(suggestionRec, std::max(1.0f, scale), Color{ 204, 164, 71, 255 });
		DrawText(suggestions[i].c_str(),
			(int)(suggestionRec.x + 12.0f * scale),
			(int)(suggestionRec.y + 6.0f * scale),
			(int)(16.0f * scale), WHITE);
		DrawTexturePro(textures.at(suggestions[i]), { 0, 0, (float)textures.at(suggestions[i]).width, (float)textures.at(suggestions[i]).height },
			{ suggestionRec.x + suggestionRec.width - rowHeight, suggestionRec.y, rowHeight, rowHeight }, { 0, 0 }, 0, WHITE);

		if (hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			selectedSuggestion = i;
	}
	return selectedSuggestion;
}

int MainWindow::Open(const std::unique_ptr<IGame>& game)
{
	const char* title = "Wordle";
	const char* giveUp = "GIVE UP";
	Rectangle card = { 0, 0, 0, 0 };
	Rectangle input = { 0, 0, 0, 0 };
	Rectangle giveUpRec = { 0, 0, 0, 0 };
	Vector2 guessScroll = { 0, 0 };
	float cardWidth = 0;
	float cardHeight = 0;
	float inputWidth = 0;
	float inputHeight = 0;
	Color gold = { 204, 164, 71, 255 };
	Color muted = { 150, 151, 139, 255 };

	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	GuiSetStyle(LISTVIEW, BORDER_WIDTH, 0);
	GuiSetStyle(SCROLLBAR, BORDER_WIDTH, 0);
	InitWindow(WindowOptions::screenWidth, WindowOptions::screenHeight, "Wordle");

	Texture2D backgroundTexture = LoadTexture("Resources/Images/Main Background.png");
	Texture2D GuessBackground = LoadTexture("Resources/Images/GuessBackground.png");

	Refresh(game.get());
	SetTargetFPS(60);

	std::unordered_map<std::string, std::shared_ptr<IItem>> items = game->GetItems();
	std::unordered_map<std::string,Texture2D> itemTextures;
	for (const auto& [name, item] : items)
	{
		std::string imagePath = "Resources/Images/" + name + ".png";
		Texture2D texture = LoadTexture(imagePath.c_str());
		itemTextures.insert({name, texture});
	}

	std::vector<std::string> categories = game->GetCategories();

	bool openInventory = false;

	while (!WindowShouldClose())
	{
		// Update 
		// --------------------------------------------------------------------------------

		WindowOptions::FullScreen();
		WindowOptions::screenWidth = GetScreenWidth();
		WindowOptions::screenHeight = GetScreenHeight();
		float scale = std::min(WindowOptions::screenWidth / 800.0f, WindowOptions::screenHeight / 450.0f);
		WindowOptions::fontSize = (int)(20.0f * scale);
		GuiSetStyle(DEFAULT, TEXT_SIZE, WindowOptions::fontSize);
		backgroundTexture.width = (float)WindowOptions::screenWidth;
		backgroundTexture.height = (float)WindowOptions::screenHeight;
		cardWidth = std::min(WindowOptions::screenWidth * 0.55f, 320.0f * scale);
		cardHeight = 100.0f * scale;
		inputWidth = 300.0f * scale;
		inputHeight = 44.0f * scale;
		card = { WindowOptions::screenWidth / 2.0f - cardWidth / 2.0f, 5.0f * scale, cardWidth, cardHeight };
		input = { card.x + cardWidth - cardWidth / 2.0f - inputWidth / 2.0f , card.y + cardHeight + 35.0f * scale, inputWidth,inputHeight };
		giveUpRec = { (WindowOptions::screenWidth / 2 - MeasureText(giveUp, WindowOptions::fontSize) / 2.0f), (card.y + cardHeight + 10.0f * scale), (float)MeasureText(giveUp,WindowOptions::fontSize), 20.0f * scale };
		Vector2 mouse = GetMousePosition();
		std::vector<std::string> suggestions = FindItemSuggestions(items, guess, m_guesses);

		if (!gameOver)
		{
			int character;
			while ((character = GetCharPressed()) > 0)
			{
				if (std::isalpha(character) && guess.size() < 24)
					guess += (char)std::toupper(character);
			}
			if (IsKeyPressed(KEY_BACKSPACE) && !guess.empty()) guess.pop_back();
			if (IsKeyPressed(KEY_ENTER) && !guess.empty())
				TryGuess(game, guess);
			if (IsInsideRectangle(mouse, input))
				SetMouseCursor(MOUSE_CURSOR_IBEAM);
		}

		if (IsInsideRectangle(mouse, giveUpRec))
		{
			SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
			if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			{
				guess.clear();
				message = "Give up? The item was " + game->GetMainItem()->GetName();
				gameOver = true;
			}
		}
		if (!IsInsideRectangle(mouse, giveUpRec)
			&& !IsInsideRectangle(mouse, input))
		{
			SetMouseCursor(MOUSE_CURSOR_DEFAULT);
		}

		// Draw 
		// --------------------------------------------------------------------------------
		BeginDrawing();
		DrawTexture(backgroundTexture, 0, 0, WHITE);

		DrawRectangleRec(card, Fade(Color{ 8, 14, 14, 255 }, 0.94f));
		DrawRectangleLinesEx(card, std::max(1.0f, scale), gold);
		DrawText(title, (int)(card.x + cardWidth / 2 - MeasureText(title, WindowOptions::fontSize) / 2), (int)(card.y + 21.0f * scale), WindowOptions::fontSize, WHITE);

		DrawText(message.c_str(), (int)(WindowOptions::screenWidth / 2 - MeasureText(message.c_str(), WindowOptions::fontSize / 1.25f) / 2), (int)(card.y + cardHeight / 1.5f), WindowOptions::fontSize / 1.25f, WHITE);
		DrawText(giveUp, giveUpRec.x, giveUpRec.y, WindowOptions::fontSize, RED);

		DrawRectangleRec(input, Color{ 17, 20, 19, 245 });
		DrawRectangleLinesEx(input, std::max(1.0f, scale), gold);
		const char* shownGuess = guess.empty() ? "Name a item..." : guess.c_str();
		DrawText(shownGuess, (int)(input.x + 14.0f * scale), (int)(input.y + 10.0f * scale), (int)(17.0f * scale), guess.empty() ? muted : WHITE);



		float guessesPanelY = input.y + inputHeight + 20.0f * scale;
		float guessesPanelHeight = std::max(80.0f * scale, WindowOptions::screenHeight - guessesPanelY - 10.0f * scale);
		Rectangle guessesPanel = {
			40.0f * scale,
			guessesPanelY,
			WindowOptions::screenWidth - 80.0f * scale,
			guessesPanelHeight
		};

		DrawGuessPanel(itemTextures,guessesPanel, &guessScroll, categories, scale,GuessBackground);
		if (!gameOver && !guess.empty())
		{
			int selectedSuggestion = DrawItemSuggestions(suggestions, input, mouse, scale,itemTextures);
			if (selectedSuggestion >= 0)
			{
				guess = suggestions[selectedSuggestion];
				TryGuess(game, guess);
			}
		}

		Rectangle restartButton = { 20.0f * scale,10.0f * scale,120.0f * scale,30.0f * scale };
		bool RestartHovered = CheckCollisionPointRec(mouse, restartButton);
		DrawRectangleRec(restartButton, RestartHovered ? DARKGRAY : GRAY);
		DrawRectangleLinesEx(restartButton, std::max(1.0f, scale), BLACK);
		DrawText("Restart", restartButton.x + (restartButton.width - MeasureText("Restart", WindowOptions::fontSize)) / 2.0f,
			restartButton.y + (restartButton.height - WindowOptions::fontSize) / 2.0f, WindowOptions::fontSize, WHITE);

		if (RestartHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
		{
			gameOver = false;
			game.get()->StartGame();
			hint.clear();
		}

		Rectangle inventoryButton = { WindowOptions::screenWidth - 140.0f * scale,10.0f * scale,120.0f * scale,30.0f * scale };
		bool inventoryHovered = CheckCollisionPointRec(mouse, inventoryButton);
		DrawRectangleRec(inventoryButton, inventoryHovered ? DARKGRAY : GRAY);
		DrawRectangleLinesEx(inventoryButton, std::max(1.0f, scale), BLACK);
		DrawText("Inventory", inventoryButton.x + (inventoryButton.width - MeasureText("Inventory", WindowOptions::fontSize)) / 2.0f,
			inventoryButton.y + (inventoryButton.height - WindowOptions::fontSize) / 2.0f, WindowOptions::fontSize, WHITE);

		if (inventoryHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
			openInventory = true;

		Rectangle hintButton = { 20.0f* scale,restartButton.y + restartButton.height + 15.0f * scale,120.0f * scale,30.0f * scale };
		bool hintHovered = CheckCollisionPointRec(mouse, hintButton);
		DrawRectangleRec(hintButton, hintHovered ? DARKGRAY : GRAY);
		DrawRectangleLinesEx(hintButton, std::max(1.0f, scale), BLACK);
		DrawText("Hint", hintButton.x + (hintButton.width - MeasureText("Hint", WindowOptions::fontSize)) / 2.0f,
			hintButton.y + (hintButton.height - WindowOptions::fontSize) / 2.0f, WindowOptions::fontSize, WHITE);

		if (hintHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && !game.get()->GetHintWasUsed())
		{
			hint = game.get()->StartSpecialEvent();
		}
		if(!hint.empty())
		DrawText(hint.c_str(), hintButton.x + (hintButton.width - MeasureText(hint.c_str(),WindowOptions::fontSize))/2.0f,
			hintButton.y + (hintButton.height - WindowOptions::fontSize) / 2.0f + 40.0f*scale, WindowOptions::fontSize, WHITE);

		DrawText(triesLeft.c_str(), (int)(WindowOptions::screenWidth - 25.0f * scale - MeasureText(triesLeft.c_str(), WindowOptions::fontSize)),
			(int)(hintButton.y + (hintButton.height - WindowOptions::fontSize) / 2.0f), WindowOptions::fontSize, WHITE);

		EndDrawing();

		if (openInventory)
		{
			CloseWindow();
			return 1;
		}
	}
	CloseWindow();
	return 0;
}



