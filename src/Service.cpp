#include "Service.h"
#include <stdexcept>

Service::Service(const double price) : price(price)
{
	if (price < 0)
	{
		throw std::invalid_argument("Некорректная цена услуги");
	}
}

double Service::getPrice() const
{
	return price;
}
