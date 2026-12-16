#pragma once
#include "IGuessedItem.h"
class IHistory {
public:
	virtual ~IHistory() = default;

	virtual std::vector<std::shared_ptr<IGuessedItem>> GetItems() = 0;
	virtual std::shared_ptr<IGuessedItem> GetItem(size_t& position) = 0;
	virtual void AddItem(std::shared_ptr<IGuessedItem> item) = 0;
};