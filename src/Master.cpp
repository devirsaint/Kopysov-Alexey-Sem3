#include "Master.h"

Master::Master(const std::string& initials, const Service& service) : initials(initials), service(service) {}

const std::string& Master::getInitials() const
{
	return initials;
}

const Service& Master::getService() const
{
	return service;
}
