#include "SaveSelectWindow.h"

void SaveSelectWindow::Refresh(IGame* game)
{
    m_game = game;
    m_saveFiles = m_game->GetPlayers();
}

int SaveSelectWindow::Open(const std::unique_ptr<IGame>& game)
{
    const char* title = "AVAILABLE SAVE FILES";
    bool openMainWindow = false;
	bool maxSaves = false;
    Rectangle panelRec = { 0,0,0,0 };
    Rectangle panelContentRec = { 0, 0, 0, 0 };
    Rectangle panelView = { 0, 0, 0, 0 };
    Vector2 panelScroll = { 0, 0 };
    Rectangle newButtonRec = { 0,0,0,0 };
    size_t selectedPlayer = 0;

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(WindowOptions::screenWidth, WindowOptions::screenHeight, "Save Select");

    GuiSetStyle(DEFAULT, TEXT_SIZE, 20);
    //SetWindowIcon(LoadImage("../../Resources/Images/heavy.png"));
    Texture2D Background = LoadTexture("Resources/Images/Save Select Background.png");

    game.get()->LoadPlayers();
    Refresh(game.get());

    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        // Update 
        // --------------------------------------------------------------------------------
        WindowOptions::FullScreen();

        WindowOptions::screenWidth = GetScreenWidth();
        WindowOptions::screenHeight = GetScreenHeight();
        WindowOptions::scale = std::min(WindowOptions::screenWidth / 800.0f, WindowOptions::screenHeight / 450.0f);
        WindowOptions::fontSize = (int)(20.0f * WindowOptions::scale);
        GuiSetStyle(DEFAULT, TEXT_SIZE, WindowOptions::fontSize);
        float panelWidth = std::min(WindowOptions::screenWidth * 0.5f, 500.0f * WindowOptions::scale);
        float panelHeight = std::min(WindowOptions::screenHeight * 0.5f, 300.0f * WindowOptions::scale);
        panelRec = { WindowOptions::screenWidth / 2.0f - panelWidth / 2.0f, 60.0f * WindowOptions::scale , panelWidth,panelHeight };
        panelContentRec = { 0, 0, panelWidth - 20, (float)m_saveFiles.size() * WindowOptions::fontSize * 2.5f + WindowOptions::fontSize / 2 };
        newButtonRec = { panelRec.x + panelWidth / 4 , panelRec.y + panelHeight + WindowOptions::fontSize, panelWidth / 2, WindowOptions::fontSize * 2.0f };
        Background.width = (float)WindowOptions::screenWidth;
        Background.height = (float)WindowOptions::screenHeight;

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

        DrawTexture(Background, 0, 0, WHITE);


        DrawRectangle(panelRec.x, panelRec.y - panelHeight / 5, panelWidth, WindowOptions::fontSize * 2, GRAY);
        DrawRectangleLines(panelRec.x, panelRec.y - panelHeight / 5, panelWidth, WindowOptions::fontSize * 2, BLACK);
        DrawText(title, (int)(panelRec.x + (panelWidth / 2) - MeasureText(title, WindowOptions::fontSize) / 2), panelRec.y - panelHeight / 5 + WindowOptions::fontSize / 2, WindowOptions::fontSize, WHITE);

        GuiScrollPanel(panelRec, NULL, panelContentRec,
            &panelScroll, &panelView);

        BeginScissorMode(
            (int)panelView.x,
            (int)panelView.y,
            (int)panelView.width,
            (int)panelView.height
        );

        int contentX = (int)(panelRec.x + panelWidth * 0.10f + panelScroll.x);
        int contentY = (int)(panelRec.y + panelScroll.y);

        for (size_t i = 0; i < m_saveFiles.size(); ++i)
        {
            int saveY = contentY + WindowOptions::fontSize / 2 + (i * WindowOptions::fontSize * 2.5f);

            DrawRectangle(contentX, saveY, panelWidth * 0.80f, WindowOptions::fontSize * 2, LIGHTGRAY);
            Rectangle buttonRec = { contentX , saveY, panelWidth * 0.80f, WindowOptions::fontSize * 2 };
            if (CheckCollisionRecs(buttonRec, panelView) &&
                GuiButton(buttonRec, m_saveFiles[i].first.c_str()))
            {
                game->SetPlayer(i);
                game->StartGame();
                openMainWindow = true;
            }
        }

        EndScissorMode();

        if (GuiButton(newButtonRec, "New Profile"))
        {          
            if(m_game->GetMaxSaves() > m_saveFiles.size())
            { 
            std::string profileName = "Save" + std::to_string(m_saveFiles.size() + 1);
            m_game->AddPlayer(profileName);
            m_game->StartGame();
            openMainWindow = true;
            }
            else
            {
                maxSaves = true;
            }
        }

        if(maxSaves)
        {
            std::string maxSavesMessage = "Maximum number of save files reached.";
            DrawText(maxSavesMessage.c_str(), (int)(WindowOptions::screenWidth / 2 - MeasureText(maxSavesMessage.c_str(), WindowOptions::fontSize) / 2),
                (int)(newButtonRec.y + newButtonRec.height + WindowOptions::fontSize), WindowOptions::fontSize, RED);
		}

        EndDrawing();

        if (openMainWindow)
        {
            CloseWindow();
                return 1;
        }
    }
    CloseWindow();
    return 0;
}
