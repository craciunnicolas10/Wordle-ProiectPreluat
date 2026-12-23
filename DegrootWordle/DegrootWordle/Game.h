#pragma once
#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>

#include "IGame.h"
#include "Observable.h"
#include "Item.h"
#include "Player.h"
#include "Inventory.h"
#include "GuessedItem.h"

using nlohmann::json;

class Game:public IGame, public Observable
{
private:
	static constexpr int m_totalTurns = 10;
	static constexpr int m_maxSaves = 10;
	static constexpr int m_hintCost = 2;
	static constexpr int m_hintThreshold = 8;

	std::vector<std::string> m_categories;
	std::unordered_map<std::string,std::shared_ptr<IItem>> m_items;
	std::vector<std::shared_ptr<IGuessedItem>> m_guessedItems;
	std::vector<std::pair<std::string, std::string>> m_players;
	std::string m_savePath;
	std::shared_ptr<IPlayer> m_player;
	std::shared_ptr<IItem> m_mainItem;

	GameStatus m_status=GameStatus::STANDBY;
	int m_remainingTurns = 0;
	bool m_hintWasUsed = false;

	static IGuessedItem::GuessStatus CompareCategory(const std::string& guessed, const std::string& reference);
	std::vector<IGuessedItem::GuessStatus> CompareWithMainItem(const std::shared_ptr<IItem>& item) const;
	void RemoveOwnedItems();
	std::shared_ptr<IItem> PickRandomItem() const;

public:
	Game(const std::string& savePath);
	~Game() = default;

	void LoadItems(const std::string& path) override;
	std::vector<std::string> GetCategories() override;
	std::string GetCategory(size_t categoryIndex) override;
	std::unordered_map<std::string,std::shared_ptr<IItem>> GetItems() override;
	std::shared_ptr<IItem> GetItem(const std::string& name) override;
	std::shared_ptr<IItem> GetMainItem() override;
	std::vector<std::shared_ptr<IGuessedItem>> GetGuessedItems() override;
	void GuessItem(const std::string& name) override;

	int GetRemainingTurns() override;
	int GetTotalTurns() override;
	int GetMaxSaves() override;
	bool GetHintWasUsed() override;
	
	void LoadPlayers() override;
	std::vector<std::pair<std::string, std::string>> GetPlayers() override;
	void AddPlayer(const std::string& name) override;
	void SetPlayer(size_t position) override;
	std::shared_ptr<IPlayer> GetPlayer() override;
	
	GameStatus GetStatus() override;
	void SaveGame() override;
	void StartGame() override;
	std::string StartSpecialEvent() override;
	void EndGame(const std::shared_ptr<IGuessedItem>& item) override;

	void AddListener(const std::shared_ptr<IListener>& listener) override;
	void RemoveListener(const std::shared_ptr<IListener>& listener) override;
	void NotifyAll() override;
};

