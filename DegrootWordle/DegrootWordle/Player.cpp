#include "Player.h"

Player::Player(const std::string& name, const std::shared_ptr<IHistory>& history, const std::string& path) :
	m_name(name), m_inventory(history), m_savePath(path)
{ }

std::string Player::GetName()
{
	return m_name;
}

std::shared_ptr<IHistory> Player::GetHistory()
{
	return m_inventory;
}

void Player::AddToHistory(std::shared_ptr<IGuessedItem> item)
{
	m_inventory->AddItem(item);
}

std::string Player::GetSavePath()
{
	return m_savePath;
}
