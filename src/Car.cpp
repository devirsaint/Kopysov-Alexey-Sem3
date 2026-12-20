#include "Car.h"

Car::Car(const std::string& model, const std::vector<Work>& works) : model(model), works(works) {}

const std::string& Car::getModel() const
{
	return model;
}

const std::vector<Work>& Car::getWorks() const
{
	return works;
}

double Car::getCost() const
{
	double cost = 0;
	for (const Work& work : works)
	{
		cost += work.getMaster().getService().getPrice();
	}
	return cost;
}
