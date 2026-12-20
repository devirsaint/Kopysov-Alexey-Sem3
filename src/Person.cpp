#include "Person.h"

int Person::nextId = 1;

Person::Person(const std::string& initials) : id(nextId++), initials(initials) {}

int Person::getId() const
{
	return id;
}

const std::string& Person::getInitials() const
{
	return initials;
}
