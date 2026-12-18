#include "Tuning.h"

Tuning::Tuning(const double price) : Service(price) {}

std::string Tuning::getName() const
{
	return "Тюнинг";
}
