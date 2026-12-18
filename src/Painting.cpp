#include "Painting.h"

Painting::Painting(const double price) : Service(price) {}

std::string Painting::getName() const
{
	return "Покраска";
}
