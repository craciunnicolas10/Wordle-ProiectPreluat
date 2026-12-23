#pragma once
#include <memory>
#include <string>
#include <vector>

class IItem {
public:
	virtual ~IItem() = default;

	virtual std::string GetName() = 0;
	virtual size_t GetCategoriesSize() = 0;
	virtual std::vector<std::string> GetCategories() = 0;
	virtual std::string GetCategory(size_t categoryIndex) = 0;
};