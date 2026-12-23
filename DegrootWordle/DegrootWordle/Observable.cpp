#include "Observable.h"

void Observable::AddListener(const std::shared_ptr<IListener>& listener)
{
	m_listeners.push_back(listener);
}

void Observable::RemoveListener(const std::shared_ptr<IListener>& listener)
{
	std::erase(m_listeners, listener);
}

void Observable::NotifyAll()
{
	for (const auto& listener : m_listeners) {
		listener->OnChange();
	}
}