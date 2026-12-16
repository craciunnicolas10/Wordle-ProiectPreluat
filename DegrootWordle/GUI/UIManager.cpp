#include "UIManager.h"

void UIManager::Run(const std::unique_ptr<IGame>& game)
{
    m_game = game.get();
    m_screen = Screen::SaveSelect;
    game->AddListener(std::shared_ptr<IListener>(this, [](IListener*) {}));

    bool running = true;
    while (running)
    {
        int result = 0;
        switch (m_screen)
        {
        case Screen::SaveSelect:
            result = m_saveSelectWindow.Open(game);
            if (result == 1)
                m_screen = Screen::Main;
            else
                running = false;
            break;
        case Screen::Main:
            result = m_mainWindow.Open(game);
            if (result == 1)
                m_screen = Screen::Inventory;
            else
                running = false;
            break;
        case Screen::Inventory:
            result = m_inventoryWindow.Open(game);
            if (result == 1)
                m_screen = Screen::Main;
            else
                running = false;
            break;
        }
    }

    game->RemoveListener(std::shared_ptr<IListener>(this, [](IListener*) {}));
}

void UIManager::OnChange()
{
    switch (m_screen)
    {
    case Screen::SaveSelect:
        m_saveSelectWindow.Refresh(m_game);
        break;
    case Screen::Main:
        m_mainWindow.Refresh(m_game);
        break;
    case Screen::Inventory:
        m_inventoryWindow.Refresh(m_game);
        break;
    }
}
