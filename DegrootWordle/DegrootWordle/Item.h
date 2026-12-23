#pragma once
#include <nlohmann/json.hpp>
#include <unordered_set>

#include "IItem.h"

using nlohmann::json;

class Item:public IItem
{
protected:
	std::string m_name;
	std::vector<std::string> m_categories;
public:
	Item(const std::string& name, const std::vector<std::string>& categories, size_t size);
	virtual ~Item() = default;

	std::string GetName() override;
	size_t GetCategoriesSize() override;
	std::vector<std::string> GetCategories() override;
	std::string GetCategory(size_t categoryIndex) override;

	static std::unordered_set<std::string> Split(const std::string& text, const std::string& separator);
};

