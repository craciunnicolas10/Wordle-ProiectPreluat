#pragma once
#include <iostream>
#include "IHistory.h"

class IPlayer {
public:
	virtual ~IPlayer() = default;

	virtual std::string GetName() = 0;
	virtual std::shared_ptr<IHistory> GetHistory() = 0;
	virtual void AddToHistory(std::shared_ptr<IGuessedItem> item) = 0;
	virtual std::string GetSavePath() = 0;
};