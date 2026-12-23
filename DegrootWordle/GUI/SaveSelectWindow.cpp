#include "SaveSelectWindow.h"

#include <algorithm>

void SaveSelectWindow::Refresh(IGame* game)
{
    m_game = game;
    m_saveFiles = m_game->GetPlayers();
}

void SaveSelectWindow::DrawTitle(Rectangle panel)
{
    const char* title = "AVAILABLE SAVE FILES";
    const int fontSize = WindowOptions::fontSize;
    const float titleY = panel.y - panel.height / 5;

    DrawRectangle((int)panel.x, (int)titleY, (int)panel.width, fontSize * 2, GRAY);
    DrawRectangleLines((int)panel.x, (int)titleY, (int)panel.width, fontSize * 2, BLACK);
    DrawText(title, (int)(panel.x + (panel.width / 2) - MeasureText(title, fontSize) / 2),
        (int)(titleY + fontSize / 2), fontSize, WHITE);
}

// Returns true if one of the saves was selected
bool SaveSelectWindow::DrawSaveList(Rectangle panel, Rectangle panelView, Vector2 scroll)
{
    const int fontSize = WindowOptions::fontSize;
    const int contentX = (int)(panel.x + panel.width * 0.10f + scroll.x);
    const int contentY = (int)(panel.y + scroll.y);
    bool selected = false;

    for (size_t i = 0; i < m_saveFiles.size(); ++i)
    {
        const int saveY = (int)(contentY + fontSize / 2 + (i * fontSize * 2.5f));
        const Rectangle button = { (float)contentX, (float)saveY, panel.width * 0.80f, (float)(fontSize * 2) };

        DrawRectangle(contentX, saveY, (int)button.width, fontSize * 2, LIGHTGRAY);
        if (CheckCollisionRecs(button, panelView) && GuiButton(button, m_saveFiles[i].first.c_str()))
        {
            m_game->SetPlayer(i);
            m_game->StartGame();
            selected = true;
        }
    }
    return selected;
}

// Returns false if the maximum number of saves was reached
bool SaveSelectWindow::TryCreateProfile()
{
    if (m_saveFiles.size() >= (size_t)m_game->GetMaxSaves())
        return false;

    m_game->AddPlayer("Save" + std::to_string(m_saveFiles.size() + 1));
    m_game->StartGame();
    return true;
}

bool SaveSelectWindow::Open(const std::unique_ptr<IGame>& game)
{
    bool playerSelected = false;
    bool maxSavesReached = false;
    Rectangle panelView = { 0, 0, 0, 0 };
    Vector2 panelScroll = { 0, 0 };

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WindowOptions::screenWidth, WindowOptions::screenHeight, "Save Select");

    Texture2D background = LoadTexture("Resources/Images/Save Select Background.png");

    game->LoadPlayers();
    Refresh(game.get());

    SetTargetFPS(60);

    while (!playerSelected && !WindowShouldClose())
    {
        // Update
        WindowOptions::Update();

        const int fontSize = WindowOptions::fontSize;
        const float scale = WindowOptions::scale;
        const float panelWidth = std::min(WindowOptions::screenWidth * 0.5f, 500.0f * scale);
        const float panelHeight = std::min(WindowOptions::screenHeight * 0.5f, 300.0f * scale);
        const Rectangle panel = { WindowOptions::screenWidth / 2.0f - panelWidth / 2.0f, 60.0f * scale, panelWidth, panelHeight };
        const Rectangle panelContent = { 0, 0, panelWidth - 20, (float)m_saveFiles.size() * fontSize * 2.5f + fontSize / 2 };
        const Rectangle newButton = { panel.x + panelWidth / 4, panel.y + panelHeight + fontSize, panelWidth / 2, fontSize * 2.0f };
        background.width = WindowOptions::screenWidth;
        background.height = WindowOptions::screenHeight;

        // Draw
        BeginDrawing();
        DrawTexture(background, 0, 0, WHITE);
        DrawTitle(panel);

        GuiScrollPanel(panel, NULL, panelContent, &panelScroll, &panelView);
        BeginScissorMode((int)panelView.x, (int)panelView.y, (int)panelView.width, (int)panelView.height);
        playerSelected = DrawSaveList(panel, panelView, panelScroll);
        EndScissorMode();

        if (GuiButton(newButton, "New Profile"))
        {
            if (TryCreateProfile())
                playerSelected = true;
            else
                maxSavesReached = true;
        }

        if (maxSavesReached)
        {
            const char* message = "Maximum number of save files reached.";
            DrawText(message, WindowOptions::screenWidth / 2 - MeasureText(message, fontSize) / 2,
                (int)(newButton.y + newButton.height + fontSize), fontSize, RED);
        }

        EndDrawing();
    }
    CloseWindow();
    return playerSelected;
}
