#pragma once
#pragma once

#include "raylib.h"
#include "raygui.h"
#include "IListener.h"
#include <vector>
#include <string>
#include <cmath>
#include "Game.h"
#include <memory>
#include "WindowOptions.h"

class SaveSelectWindow
{
public:
    int Open(const std::unique_ptr<IGame>& game);
    void Refresh(IGame* game);

private:
    IGame* m_game = nullptr;
    std::vector<std::pair<std::string, std::string>> m_saveFiles;
};
