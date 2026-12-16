#include "Observable.h"

void Observable::AddListener(const std::shared_ptr<IListener>& listener)
{
	m_listeners.push_back(listener);
}

void Observable::RemoveListener(const std::shared_ptr<IListener>& listener)
{
	auto func = [listener](std::shared_ptr<IListener> el)
		{
			return el == listener;
		};

	m_listeners.erase(std::remove_if(m_listeners.begin(), m_listeners.end(), func), m_listeners.end());
}

void Observable::NotifyAll()
{
	for (auto it : m_listeners) {
		it->OnChange();
	};
}