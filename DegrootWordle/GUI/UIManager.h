#pragma once

#include "IListener.h"
#include "InventoryWindow.h"
#include "MainWindow.h"
#include "SaveSelectWindow.h"
#include <memory>

class UIManager : public IListener
{
public:
    void Run(const std::unique_ptr<IGame>& game);
    void OnChange() override;

private:
    enum class Screen
    {
        SaveSelect,
        Main,
        Inventory
    };

    // Returns false when the user closed the window
    bool OpenCurrentScreen(const std::unique_ptr<IGame>& game);
    static Screen NextScreen(Screen screen);

    Screen m_screen = Screen::SaveSelect;
    IGame* m_game = nullptr;
    SaveSelectWindow m_saveSelectWindow;
    MainWindow m_mainWindow;
    InventoryWindow m_inventoryWindow;
};
