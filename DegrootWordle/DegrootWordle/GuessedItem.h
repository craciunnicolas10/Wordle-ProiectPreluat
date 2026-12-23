#pragma once
#include <nlohmann/json.hpp>

#include "IGuessedItem.h"
#include "Item.h"

using nlohmann::json;

class GuessedItem:public IGuessedItem,public Item
{
private:
	std::vector<std::string> m_properties;
	std::vector<GuessStatus> m_guessed;
public:
	GuessedItem(const std::string& name, const std::vector<std::string>& categories, size_t size);
	GuessedItem(const std::string& name, const std::vector<std::string>& categories, size_t size, const std::vector<std::string>& properties, const std::vector<GuessStatus>& guessed);
	GuessedItem(const std::string& name, const std::vector<std::string>& categories, size_t size, const std::vector<GuessStatus>& guessed);

	~GuessedItem() = default;

	std::string GetName() override;
	size_t GetCategoriesSize() override;
	std::vector<std::string> GetCategories() override;
	std::string GetCategory(size_t categoryIndex) override;

	std::vector<std::string> GetGuessedProperties() override;
	std::string GetGuessedProperty(size_t property) override;
	std::vector<GuessStatus> GetGuessedCategoriesStatus() override;
	GuessStatus GetGuessedCategoryStatus(size_t category) override;

	void to_json(json& j, const GuessedItem& i);
	void from_json(const json& j, GuessedItem& i);
};

