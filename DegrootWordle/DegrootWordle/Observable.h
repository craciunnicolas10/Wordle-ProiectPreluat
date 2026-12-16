#pragma once
#include <algorithm>
#include <memory>
#include <vector>
#include "IListener.h"

class Observable
{
public:
	void AddListener(const std::shared_ptr<IListener>& listener);
	void RemoveListener(const std::shared_ptr<IListener>& listener);

	void NotifyAll();
private:
	std::vector<std::shared_ptr<IListener>> m_listeners;
};