#include "ServiceCatalog.h"
#include <stdexcept>

ServiceCatalog::ServiceCatalog(const std::vector<Repair>& repairs, const std::vector<Painting>& paintings,
	const std::vector<Washing>& washings, const std::vector<DryCleaning>& cleanings,
	const std::vector<Tuning>& tunings)
	: repairs(repairs), paintings(paintings), washings(washings), cleanings(cleanings), tunings(tunings) {}

std::size_t ServiceCatalog::size() const
{
	return repairs.size() + paintings.size() + washings.size() + cleanings.size() + tunings.size();
}

const Service& ServiceCatalog::operator [] (const std::size_t index) const
{
	std::size_t position = index;
	if (position < repairs.size())
	{
		return repairs[position];
	}
	position -= repairs.size();
	if (position < paintings.size())
	{
		return paintings[position];
	}
	position -= paintings.size();
	if (position < washings.size())
	{
		return washings[position];
	}
	position -= washings.size();
	if (position < cleanings.size())
	{
		return cleanings[position];
	}
	position -= cleanings.size();
	if (position < tunings.size())
	{
		return tunings[position];
	}
	throw std::out_of_range("Выход за границы каталога услуг");
}
