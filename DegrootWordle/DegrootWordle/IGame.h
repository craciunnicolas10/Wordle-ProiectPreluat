#pragma once
#include <unordered_map>
#include <utility>

#include "IListener.h"
#include "IGuessedItem.h"
#include "IPlayer.h"

class IGame {
public:
	enum GameStatus {
		STANDBY,
		STARTED,
		WON,
		LOST
	};
	virtual ~IGame() = default;

	virtual void LoadItems(const std::string& path) = 0;
	virtual std::vector<std::string> GetCategories() = 0;
	virtual std::string GetCategory(size_t categoryIndex) = 0;
	virtual std::unordered_map<std::string, std::shared_ptr<IItem>> GetItems() = 0;
	virtual std::shared_ptr<IItem> GetItem(const std::string& name) = 0;
	virtual std::shared_ptr<IItem> GetMainItem() = 0;
	virtual std::vector<std::shared_ptr<IGuessedItem>> GetGuessedItems() = 0;
	virtual void GuessItem(const std::string& name) = 0;

	virtual int GetRemainingTurns() = 0;
	virtual int GetTotalTurns() = 0;
	virtual int GetMaxSaves() = 0;
	virtual bool GetHintWasUsed() = 0;
	
	virtual void LoadPlayers() = 0;
	virtual std::vector<std::pair<std::string, std::string>> GetPlayers() = 0;
	virtual void AddPlayer(const std::string& name) = 0;
	virtual void SetPlayer(size_t position) = 0;
	virtual std::shared_ptr<IPlayer> GetPlayer() = 0;
	
	virtual GameStatus GetStatus() = 0;
	virtual void SaveGame() = 0;
	virtual void StartGame() = 0;
	virtual std::string StartSpecialEvent() = 0;
	virtual void EndGame(const std::shared_ptr<IGuessedItem>& item) = 0;

	virtual void AddListener(const std::shared_ptr<IListener>& listener) = 0;
	virtual void RemoveListener(const std::shared_ptr<IListener>& listener) = 0;
	virtual void NotifyAll() = 0;
};