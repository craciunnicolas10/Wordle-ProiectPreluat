#pragma once
#include <cstdint>

#include "IItem.h"

class IGuessedItem:public IItem{
public:
	enum GuessStatus:uint8_t {
		NO,
		INTERMEDIARY,
		YES
	};

	virtual ~IGuessedItem() = default;

	virtual std::vector<std::string> GetGuessedProperties() = 0;
	virtual std::string GetGuessedProperty(size_t property) = 0;
	virtual std::vector<GuessStatus> GetGuessedCategoriesStatus() = 0;
	virtual GuessStatus GetGuessedCategoryStatus(size_t category) = 0;
};