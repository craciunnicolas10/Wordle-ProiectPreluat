#include "Inventory.h"

Inventory::Inventory(std::vector<std::shared_ptr<IGuessedItem>> items):m_items(items){}

Inventory::Inventory()
{
}

std::vector<std::shared_ptr<IGuessedItem>> Inventory::GetItems()
{
	return m_items;
}

std::shared_ptr<IGuessedItem> Inventory::GetItem(size_t& position)
{
	return m_items[position];
}

void Inventory::AddItem(std::shared_ptr<IGuessedItem> item)
{
	m_items.push_back(item);
}

void Inventory::to_json(json& j, const Inventory& inventory)
{
	std::vector<std::tuple<std::string,std::vector<std::string>, std::vector<std::string>, std::vector<IGuessedItem::GuessStatus>>> buffer;
	buffer.resize(inventory.m_items.size());
	for (int i = 0;i < buffer.size();i++) {
		std::get<0>(buffer[i]) = (*dynamic_cast<GuessedItem*>(inventory.m_items[i].get())).GetName();
		std::get<1>(buffer[i]) = (*dynamic_cast<GuessedItem*>(inventory.m_items[i].get())).GetCategories();
		std::get<2>(buffer[i]) = (*dynamic_cast<GuessedItem*>(inventory.m_items[i].get())).GetGuessedProperties();
		std::get<3>(buffer[i]) = (*dynamic_cast<GuessedItem*>(inventory.m_items[i].get())).GetGuessedCategoriesStatus();
	}
	j = json{ { "items",buffer } };
}

void Inventory::from_json(const json& j, Inventory& inventory)
{
	std::vector<std::tuple<std::string,std::vector<std::string>, std::vector<std::string>, std::vector<IGuessedItem::GuessStatus>>> buffer;
	inventory.m_items.clear();
	j.at("items").get_to(buffer);
	inventory.m_items.resize(buffer.size());
	for (int i = 0;i < buffer.size();i++) {
		auto size=std::get<1>(buffer[i]).size();
		inventory.m_items[i] = std::make_shared<GuessedItem>(std::get<0>(buffer[i]), std::get<1>(buffer[i]), size, std::get<2>(buffer[i]), std::get<3>(buffer[i]));
	}
}
