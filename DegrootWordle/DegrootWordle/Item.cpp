#include "Item.h"

Item::Item(std::string name,std::vector<std::string>& categories,size_t& size):m_name(name)
{
	m_categories.reserve(size);
	m_categories = categories;
}

std::string Item::GetName()
{
	return m_name;
}

size_t Item::GetCategoriesSize()
{
	return m_categories.size();
}

std::vector<std::string> Item::GetCategories()
{
	return m_categories;
}

std::string Item::GetCategory(size_t& categoryIndex)
{
	return m_categories[categoryIndex];
}

std::unordered_set<std::string> Item::Split(std::string st, std::string criteria)
{
	std::unordered_set<std::string> finalst;
	while (st.size() > 0) {
		auto pos=st.find(criteria);
		if (pos != st.npos) {
			finalst.insert(st.substr(0, pos));
			st.erase(0, pos+criteria.size());
		}
		else {
			finalst.insert(st);
			st.clear();
			return finalst;
		}
	}
	return finalst;
}
