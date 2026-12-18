#include "DryCleaning.h"

DryCleaning::DryCleaning(const double price) : Service(price) {}

std::string DryCleaning::getName() const
{
	return "Химчистка";
}
