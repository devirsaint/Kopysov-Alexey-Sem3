#include "Repair.h"

Repair::Repair(const double price) : Service(price) {}

std::string Repair::getName() const
{
	return "Ремонт";
}
