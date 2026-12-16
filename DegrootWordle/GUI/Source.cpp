#include "WindowOptions.h"
#include "SaveSelectWindow.h"
#include "InventoryWindow.h"
#include "MainWindow.h"
#include "UIManager.h"
#define RAYGUI_IMPLEMENTATION
#include "raygui.h"


int main()
{
    const std::string resourcesPath = "Resources";

    std::unique_ptr<IGame> game =std::make_unique<Game>(resourcesPath + "/Saves");

    game->LoadItems(resourcesPath + "/Items.json");

    UIManager uiManager;
    uiManager.Run(game);

    return 0;
}