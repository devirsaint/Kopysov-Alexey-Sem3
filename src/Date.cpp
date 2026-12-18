#include "Date.h"
#include <stdexcept>

Date::Date() : day(0), month(0), year(0) {}

Date::Date(const int day, const int month, const int year) : day(day), month(month), year(year)
{
	if (year < 1 || year > 9999 || month < 1 || month > 12)
	{
		throw std::invalid_argument("Неверная дата");
	}

	const bool leapYear = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
	const int days[] = { 31, leapYear ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	if (day < 1 || day > days[month - 1])
	{
		throw std::invalid_argument("Неверная дата");
	}
}

bool Date::isEmpty() const
{
	return year == 0;
}

bool Date::operator < (const Date& other) const
{
	if (year != other.year)
	{
		return year < other.year;
	}
	if (month != other.month)
	{
		return month < other.month;
	}
	return day < other.day;
}

std::string Date::toString() const
{
	if (isEmpty())
	{
		return "";
	}
	const std::string yearText = std::to_string(year);
	return (day < 10 ? "0" : "") + std::to_string(day) + "."
		+ (month < 10 ? "0" : "") + std::to_string(month) + "."
		+ std::string(4 - yearText.size(), '0') + yearText;
}
