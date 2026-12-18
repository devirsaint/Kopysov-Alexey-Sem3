#include "Work.h"

Work::Work(const Master& master, const Date& date) : master(master), date(date) {}

const Master& Work::getMaster() const
{
	return master;
}

const Date& Work::getDate() const
{
	return date;
}
