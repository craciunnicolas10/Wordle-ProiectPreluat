#include "Game.h"

Game::Game(const std::string& savePath):m_savePath(savePath) {
	m_remainingTurns = 0;
}

void Game::LoadItems(const std::string& path)
{
	m_items.clear();
	std::ifstream f(path);
	json itemData = json::parse(f);
	m_categories = itemData.at("categories").get<std::vector<std::string>>();
	std::vector<std::pair<std::string,std::vector<std::string>>> buffer = itemData.at("items").get <std::vector<std::pair<std::string, std::vector<std::string>>>>();
	size_t size;
	for (auto item : buffer) {
		size = item.second.size();
		std::string name = item.first;
		std::vector<std::string> categories = item.second;
		m_items.insert({ name,std::make_shared<Item>(name,categories,size) });
	}
	NotifyAll();
}

std::vector<std::string> Game::GetCategories()
{
	return m_categories;
}

std::string Game::GetCategory(size_t& categoryIndex)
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

void Game::GuessItem(const std::string& name)
{
	if (m_status == GameStatus::STARTED && m_items.contains(name)) {
		auto item = GetItem(name);
		if (item.get()->GetCategoriesSize() ==m_mainItem.get()->GetCategoriesSize()) {
			std::string referenceName = m_mainItem.get()->GetName();
			std::vector<std::string> categories = item.get()->GetCategories();
			std::vector<std::string> referenceCategories = m_mainItem.get()->GetCategories();
			std::vector<IGuessedItem::GuessStatus> status(referenceCategories.size());
			size_t size = categories.size();
			bool winCondition = false;

			if (name == referenceName) {
				for (int i = 0; i < size; i++) {
					status[i] = IGuessedItem::GuessStatus::YES;
				}
				winCondition = true;
			}
			else {
				for (int i = 0; i < size; i++) {
					auto category = Item::Split(categories[i], ", ");
					auto referenceCategory = Item::Split(referenceCategories[i], ", ");

					size_t counter = 0;
					size_t referenceCounter = referenceCategory.size();
					for (auto propriety : category) {
						if (referenceCategory.contains(propriety))
							counter++;
						else
							continue;
					}

					if (counter == referenceCounter) {
						status[i] = IGuessedItem::GuessStatus::YES;
					}
					else if (counter < referenceCounter && counter>0)
						status[i] = IGuessedItem::GuessStatus::INTERMEDIARY;
					else
						status[i] = IGuessedItem::GuessStatus::NO;
				}
			}

			std::shared_ptr<IGuessedItem> guessedItem = std::make_shared<GuessedItem>(name, categories, size, status);

			m_guessedItems.push_back(guessedItem);
			m_remainingTurns--;
			if (m_remainingTurns <= 0 && !winCondition) {
				EndGame(guessedItem);
			}
			else if (winCondition) {
				EndGame(guessedItem);
			}
			NotifyAll();
		}
	}
	else return;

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
	int i = 0;
	for (const auto& entry : std::filesystem::directory_iterator(m_savePath)) {

		std::filesystem::path outfilename = entry.path();
		std::string path = outfilename.string();

		if (path.ends_with(".json")) {
			auto name = path.substr(path.find_last_of("\\")+1, path.size() - m_savePath.size() - 6);
			m_players.push_back({ name,path });
			i++;
		}

		if (i >= m_maxSaves)
			break;
	}

	NotifyAll();
}

std::vector<std::pair<std::string, std::string>> Game::GetPlayers()
{
	return m_players;
}

void Game::AddPlayer(const std::string& name)
{
	if(m_players.size()>=m_maxSaves)
		return;
	else
	{
		auto path = m_savePath + "\\" + name + ".json";
		m_players.push_back(std::pair<std::string, std::string>({ name,path }));
		std::shared_ptr<IHistory> inventory = std::make_shared<Inventory>();
		m_player = std::make_shared<Player>(name, inventory, path);
		SaveGame();

		NotifyAll();
	}
}

void Game::SetPlayer(const size_t& position)
{
	std::ifstream f(m_players[position].second);
	json playerData=json::parse(f);
	Inventory buffer;
	buffer.from_json(playerData, buffer);
	std::shared_ptr<IHistory> inventory = std::make_shared<Inventory>(buffer.GetItems());
	m_player = std::make_shared<Player>(m_players[position].first, inventory, m_players[position].second);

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
	std::ofstream o(m_player->GetSavePath());
	Inventory inventory = *(dynamic_cast<Inventory*>(m_player->GetHistory().get()));
	json playerData;
	inventory.to_json(playerData, inventory);
	o << playerData;
}

void Game::StartGame()
{
	if (!m_player)
		return;

	auto inventory = m_player.get()->GetHistory();
	for (auto item : inventory.get()->GetItems()) {
		std::string name = item->GetName();
		if (m_items.contains(name))
			m_items.erase(name);
	}

	if (m_items.empty())
		return;

	m_guessedItems.clear();

	srand(time(0));
	int randomNum = rand() % m_items.size();
	auto it = m_items.begin();
	for (int i = 0; i < randomNum; i++) {
		it++;
	}

	auto name = it->second.get()->GetName();
	auto categories = it->second.get()->GetCategories();
	auto size = it->second.get()->GetCategoriesSize();
	m_mainItem = std::make_shared<Item>(name, categories, size);

	m_remainingTurns = m_totalTurns;
	m_status = GameStatus::STARTED;
	m_hintWasUsed = false;

	NotifyAll();
}

std::string Game::StartSpecialEvent()
{
	if (m_remainingTurns > m_hintCost && m_remainingTurns <= m_hintThreshold && !m_hintWasUsed) {
		m_remainingTurns -= m_hintCost;
		m_hintWasUsed = true;
		size_t position = m_mainItem.get()->GetCategoriesSize() - 1;
		NotifyAll();
		return m_mainItem.get()->GetCategory(position);
	}
	else if (m_remainingTurns > 8)
	{
		NotifyAll();
		return "Too Many Lives";
	}
	else
	{
		NotifyAll();
		return "Not Enough Lives";
	}
}

void Game::EndGame(const std::shared_ptr<IGuessedItem>& item)
{
	m_remainingTurns = 0;
	if (item.get()->GetName() != m_mainItem.get()->GetName()) {
		m_status = GameStatus::LOST;
		return;
	}
	m_player.get()->AddToHistory(item);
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
