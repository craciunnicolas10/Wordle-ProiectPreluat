#include "Game.h"

#include <cstdlib>
#include <ctime>
#include <iterator>

Game::Game(const std::string& savePath) : m_savePath(savePath) {}

void Game::LoadItems(const std::string& path)
{
	using ItemEntry = std::pair<std::string, std::vector<std::string>>;

	m_items.clear();
	std::ifstream file(path);
	const json itemData = json::parse(file);
	m_categories = itemData.at("categories").get<std::vector<std::string>>();
	for (const auto& [name, categories] : itemData.at("items").get<std::vector<ItemEntry>>()) {
		m_items.insert({ name, std::make_shared<Item>(name, categories, categories.size()) });
	}
	NotifyAll();
}

std::vector<std::string> Game::GetCategories()
{
	return m_categories;
}

std::string Game::GetCategory(size_t categoryIndex)
{
	return m_categories[categoryIndex];
}

std::unordered_map<std::string,std::shared_ptr<IItem>> Game::GetItems()
{
	return m_items;
}

std::shared_ptr<IItem> Game::GetItem(const std::string& name)
{
	auto it = m_items.find(name);
	if (it == m_items.end())
		return nullptr;
	return it->second;
}

std::shared_ptr<IItem> Game::GetMainItem()
{
	return m_mainItem;
}

std::vector<std::shared_ptr<IGuessedItem>> Game::GetGuessedItems()
{
	return m_guessedItems;
}

IGuessedItem::GuessStatus Game::CompareCategory(const std::string& guessed, const std::string& reference)
{
	const auto guessedProperties = Item::Split(guessed, ", ");
	const auto referenceProperties = Item::Split(reference, ", ");

	size_t matches = 0;
	for (const auto& property : guessedProperties) {
		if (referenceProperties.contains(property))
			matches++;
	}

	if (matches == referenceProperties.size())
		return IGuessedItem::GuessStatus::YES;
	if (matches > 0)
		return IGuessedItem::GuessStatus::INTERMEDIARY;
	return IGuessedItem::GuessStatus::NO;
}

std::vector<IGuessedItem::GuessStatus> Game::CompareWithMainItem(const std::shared_ptr<IItem>& item) const
{
	const auto categories = item->GetCategories();
	if (item->GetName() == m_mainItem->GetName())
		return std::vector<IGuessedItem::GuessStatus>(categories.size(), IGuessedItem::GuessStatus::YES);

	const auto referenceCategories = m_mainItem->GetCategories();
	std::vector<IGuessedItem::GuessStatus> status;
	status.reserve(categories.size());
	for (size_t i = 0; i < categories.size(); i++) {
		status.push_back(CompareCategory(categories[i], referenceCategories[i]));
	}
	return status;
}

void Game::GuessItem(const std::string& name)
{
	if (m_status != GameStatus::STARTED)
		return;

	const auto item = GetItem(name);
	if (!item || item->GetCategoriesSize() != m_mainItem->GetCategoriesSize())
		return;

	const auto guessedItem = std::make_shared<GuessedItem>(
		name, item->GetCategories(), item->GetCategoriesSize(), CompareWithMainItem(item));
	m_guessedItems.push_back(guessedItem);
	m_remainingTurns--;

	const bool isCorrect = name == m_mainItem->GetName();
	if (isCorrect || m_remainingTurns <= 0)
		EndGame(guessedItem);

	NotifyAll();
}

int Game::GetRemainingTurns()
{
	return m_remainingTurns;
}

int Game::GetTotalTurns()
{
	return m_totalTurns;
}

int Game::GetMaxSaves()
{
	return m_maxSaves;
}

bool Game::GetHintWasUsed()
{
	return m_hintWasUsed;
}

void Game::LoadPlayers()
{
	m_players.clear();
	for (const auto& entry : std::filesystem::directory_iterator(m_savePath)) {
		if (m_players.size() >= m_maxSaves)
			break;

		const std::filesystem::path& path = entry.path();
		if (path.extension() == ".json")
			m_players.push_back({ path.stem().string(), path.string() });
	}

	NotifyAll();
}

std::vector<std::pair<std::string, std::string>> Game::GetPlayers()
{
	return m_players;
}

void Game::AddPlayer(const std::string& name)
{
	if (m_players.size() >= m_maxSaves)
		return;

	const std::string path = m_savePath + "\\" + name + ".json";
	m_players.push_back({ name, path });
	m_player = std::make_shared<Player>(name, std::make_shared<Inventory>(), path);
	SaveGame();

	NotifyAll();
}

void Game::SetPlayer(size_t position)
{
	const auto& [name, path] = m_players[position];
	std::ifstream file(path);
	const json playerData = json::parse(file);

	const auto inventory = std::make_shared<Inventory>();
	inventory->from_json(playerData, *inventory);
	m_player = std::make_shared<Player>(name, inventory, path);

	NotifyAll();
}

std::shared_ptr<IPlayer> Game::GetPlayer()
{
	return m_player;
}

IGame::GameStatus Game::GetStatus()
{
	return m_status;
}

void Game::SaveGame()
{
	Inventory inventory(m_player->GetHistory()->GetItems());
	json playerData;
	inventory.to_json(playerData, inventory);

	std::ofstream file(m_player->GetSavePath());
	file << playerData;
}

void Game::RemoveOwnedItems()
{
	for (const auto& item : m_player->GetHistory()->GetItems()) {
		m_items.erase(item->GetName());
	}
}

std::shared_ptr<IItem> Game::PickRandomItem() const
{
	srand(static_cast<unsigned int>(time(nullptr)));
	return std::next(m_items.begin(), rand() % m_items.size())->second;
}

void Game::StartGame()
{
	if (!m_player)
		return;

	RemoveOwnedItems();
	if (m_items.empty())
		return;

	m_guessedItems.clear();
	m_mainItem = PickRandomItem();
	m_remainingTurns = m_totalTurns;
	m_status = GameStatus::STARTED;
	m_hintWasUsed = false;

	NotifyAll();
}

std::string Game::StartSpecialEvent()
{
	std::string result;
	if (m_remainingTurns > m_hintThreshold) {
		result = "Too Many Lives";
	}
	else if (m_remainingTurns <= m_hintCost || m_hintWasUsed) {
		result = "Not Enough Lives";
	}
	else {
		m_remainingTurns -= m_hintCost;
		m_hintWasUsed = true;
		result = m_mainItem->GetCategory(m_mainItem->GetCategoriesSize() - 1);
	}

	NotifyAll();
	return result;
}

void Game::EndGame(const std::shared_ptr<IGuessedItem>& item)
{
	m_remainingTurns = 0;
	if (item->GetName() != m_mainItem->GetName()) {
		m_status = GameStatus::LOST;
		return;
	}
	m_player->AddToHistory(item);
	m_status = GameStatus::WON;
	SaveGame();
}

void Game::AddListener(const std::shared_ptr<IListener>& listener)
{
	Observable::AddListener(listener);
}

void Game::RemoveListener(const std::shared_ptr<IListener>& listener)
{
	Observable::RemoveListener(listener);
}

void Game::NotifyAll()
{
	Observable::NotifyAll();
}
