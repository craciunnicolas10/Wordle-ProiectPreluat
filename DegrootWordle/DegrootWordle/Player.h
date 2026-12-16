#pragma once
#include "IPlayer.h"
class Player:public IPlayer
{
private:
	std::shared_ptr<IHistory> m_inventory;
	std::string m_name;
	std::string m_savePath;
public:
	Player(const std::string& name,const std::shared_ptr<IHistory>& history,const std::string& path);
	~Player() = default;

	std::string GetName() override;
	std::shared_ptr<IHistory> GetHistory() override;
	void AddToHistory(std::shared_ptr<IGuessedItem> item) override;
	std::string GetSavePath() override;
};

