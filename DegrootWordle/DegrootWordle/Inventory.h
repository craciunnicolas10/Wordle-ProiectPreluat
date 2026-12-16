#pragma once
#include <nlohmann/json.hpp>

#include "IHistory.h"
#include "GuessedItem.h"

using nlohmann::json;

class Inventory:public IHistory
{
private:
	std::vector<std::shared_ptr<IGuessedItem>> m_items;
public:
	Inventory(std::vector<std::shared_ptr<IGuessedItem>> items);
	Inventory();
	virtual ~Inventory() = default;

	std::vector<std::shared_ptr<IGuessedItem>> GetItems() override;
	std::shared_ptr<IGuessedItem> GetItem(size_t& position) override;
	void AddItem(std::shared_ptr<IGuessedItem> item) override;

	void to_json(json& j, const Inventory& i);
	void from_json(const json& j, Inventory& i);
};

