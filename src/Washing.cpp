#include "Washing.h"

Washing::Washing(const double price) : Service(price) {}

std::string Washing::getName() const
{
	return "Мойка";
}
