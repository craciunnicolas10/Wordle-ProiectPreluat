#include "GuessedItem.h"

GuessedItem::GuessedItem(const std::string& name, const std::vector<std::string>& categories, size_t size) :Item::Item(name, categories, size) {}

GuessedItem::GuessedItem(const std::string& name, const std::vector<std::string>& categories, size_t size, const std::vector<std::string>& properties,
	const std::vector<GuessStatus>& guessed):Item::Item(name, categories,size),m_properties(properties),m_guessed(guessed) {}

GuessedItem::GuessedItem(const std::string& name, const std::vector<std::string>& categories, size_t size, const std::vector<GuessStatus>& guessed)
	:Item::Item(name, categories, size), m_guessed(guessed) {}


std::string GuessedItem::GetName()
{
	return Item::GetName();
}

size_t GuessedItem::GetCategoriesSize()
{
	return Item::GetCategoriesSize();
}

std::vector<std::string> GuessedItem::GetCategories()
{
	return Item::GetCategories();
}

std::string GuessedItem::GetCategory(size_t categoryIndex)
{
	return Item::GetCategory(categoryIndex);
}

std::vector<std::string> GuessedItem::GetGuessedProperties()
{
	return m_properties;
}

std::string GuessedItem::GetGuessedProperty(size_t property)
{
	return m_properties[property];
}

std::vector<IGuessedItem::GuessStatus> GuessedItem::GetGuessedCategoriesStatus()
{
	return m_guessed;
}

IGuessedItem::GuessStatus GuessedItem::GetGuessedCategoryStatus(size_t category)
{
	return m_guessed[category];
}

void GuessedItem::to_json(json& j, const GuessedItem& i)
{
	j = json{ { "name",i.m_name },{ "categories", i.m_categories }, { "properties", i.m_properties }, 
		{ "guessedStatus", i.m_guessed }};
}


void GuessedItem::from_json(const json& j, GuessedItem& i)
{
	j.at("name").get_to(i.m_name);
	j.at("categories").get_to(i.m_categories);
	j.at("properties").get_to(i.m_properties);
	j.at("guessedStatus").get_to(i.m_guessed);
}
