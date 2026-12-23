#include "Item.h"

Item::Item(const std::string& name, const std::vector<std::string>& categories, size_t size):m_name(name)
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

std::string Item::GetCategory(size_t categoryIndex)
{
	return m_categories[categoryIndex];
}

std::unordered_set<std::string> Item::Split(const std::string& text, const std::string& separator)
{
	std::unordered_set<std::string> parts;
	size_t start = 0;
	while (start < text.size()) {
		const size_t end = text.find(separator, start);
		if (end == std::string::npos) {
			parts.insert(text.substr(start));
			break;
		}
		parts.insert(text.substr(start, end - start));
		start = end + separator.size();
	}
	return parts;
}
