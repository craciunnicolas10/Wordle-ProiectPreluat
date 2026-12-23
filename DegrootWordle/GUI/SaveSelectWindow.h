#pragma once

#include "raylib.h"
#include "raygui.h"
#include <memory>
#include <string>
#include <utility>
#include <vector>
#include "Game.h"
#include "WindowOptions.h"

class SaveSelectWindow
{
public:
    // Returns true if a player was selected, false if the window was closed
    bool Open(const std::unique_ptr<IGame>& game);
    void Refresh(IGame* game);

private:
    void DrawTitle(Rectangle panel);
    bool DrawSaveList(Rectangle panel, Rectangle panelView, Vector2 scroll);
    bool TryCreateProfile();

    IGame* m_game = nullptr;
    std::vector<std::pair<std::string, std::string>> m_saveFiles;
};
