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

    Screen m_screen = Screen::SaveSelect;
    IGame* m_game = nullptr;
    SaveSelectWindow m_saveSelectWindow;
    MainWindow m_mainWindow;
    InventoryWindow m_inventoryWindow;
};
