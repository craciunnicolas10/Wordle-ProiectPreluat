#include "Inventory.h"

Inventory::Inventory(const std::vector<std::shared_ptr<IGuessedItem>>& items) : m_items(items) {}

std::vector<std::shared_ptr<IGuessedItem>> Inventory::GetItems()
{
	return m_items;
}

std::shared_ptr<IGuessedItem> Inventory::GetItem(size_t position)
{
	return m_items[position];
}

void Inventory::AddItem(std::shared_ptr<IGuessedItem> item)
{
	m_items.push_back(item);
}

void Inventory::to_json(json& j, const Inventory& inventory)
{
	std::vector<SavedItem> savedItems;
	savedItems.reserve(inventory.m_items.size());
	for (const auto& item : inventory.m_items) {
		savedItems.emplace_back(item->GetName(), item->GetCategories(),
			item->GetGuessedProperties(), item->GetGuessedCategoriesStatus());
	}
	j = json{ { "items", savedItems } };
}

void Inventory::from_json(const json& j, Inventory& inventory)
{
	const auto savedItems = j.at("items").get<std::vector<SavedItem>>();
	inventory.m_items.clear();
	inventory.m_items.reserve(savedItems.size());
	for (const auto& [name, categories, properties, status] : savedItems) {
		inventory.m_items.push_back(
			std::make_shared<GuessedItem>(name, categories, categories.size(), properties, status));
	}
}
