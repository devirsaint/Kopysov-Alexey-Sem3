#include "Master.h"

Master::Master(const std::string& initials, const Service& service) : Person(initials), service(service) {}

const Service& Master::getService() const
{
	return service;
}
