#include "Client.h"
#include <cmath>
#include <stdexcept>

Client::Client(const std::string& initials, const std::vector<Car>& cars, const double discount)
	: initials(initials), cars(cars), discount(discount)
{
	if (discount < 0 || discount > 100)
	{
		throw std::invalid_argument("Скидка должна быть от 0 до 100 процентов");
	}
}

const std::string& Client::getInitials() const
{
	return initials;
}

const std::vector<Car>& Client::getCars() const
{
	return cars;
}

double Client::getDiscount() const
{
	return discount;
}

double Client::getCost() const
{
	double cost = 0;
	for (const Car& car : cars)
	{
		cost += car.getCost();
	}
	const double total = cost - cost * discount / 100;
	return std::round(total * 100) / 100;
}
