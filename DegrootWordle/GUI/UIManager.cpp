#include "UIManager.h"

void UIManager::Run(const std::unique_ptr<IGame>& game)
{
    m_game = game.get();
    m_screen = Screen::SaveSelect;

    // The UIManager is owned by the caller, so the pointer must not delete it
    const std::shared_ptr<IListener> self(this, [](IListener*) {});
    game->AddListener(self);

    while (OpenCurrentScreen(game))
        m_screen = NextScreen(m_screen);

    game->RemoveListener(self);
}

bool UIManager::OpenCurrentScreen(const std::unique_ptr<IGame>& game)
{
    switch (m_screen)
    {
    case Screen::SaveSelect:
        return m_saveSelectWindow.Open(game);
    case Screen::Main:
        return m_mainWindow.Open(game);
    case Screen::Inventory:
        return m_inventoryWindow.Open(game);
    }
    return false;
}

UIManager::Screen UIManager::NextScreen(Screen screen)
{
    // SaveSelect and Inventory both lead to the main window
    return screen == Screen::Main ? Screen::Inventory : Screen::Main;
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
