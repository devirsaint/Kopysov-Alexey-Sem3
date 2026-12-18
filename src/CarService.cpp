#include "CarService.h"
#include <stdexcept>

CarService::CarService(const std::vector<Client>& clients) : clients(clients) {}

const std::vector<Client>& CarService::getClients() const
{
	return clients;
}

std::vector<std::string> CarService::getCarModels() const
{
	std::vector<std::string> models;
	for (const Client& client : clients)
	{
		for (const Car& car : client.getCars())
		{
			models.push_back(car.getModel());
		}
	}
	return models;
}

std::vector<CarService::CarInfo> CarService::findCars(const std::string& model) const
{
	std::vector<CarInfo> result;
	for (const Client& client : clients)
	{
		for (const Car& car : client.getCars())
		{
			if (car.getModel() == model)
			{
				result.push_back({ client.getInitials(), car });
			}
		}
	}
	return result;
}

std::vector<CarService::ReportEntry> CarService::getCompletedWorks(const std::string& initials,
	const Date& begin, const Date& end) const
{
	if (begin.isEmpty() || end.isEmpty() || end < begin)
	{
		throw std::invalid_argument("Неверный отчётный период");
	}

	std::vector<ReportEntry> result;
	for (const Client& client : clients)
	{
		for (const Car& car : client.getCars())
		{
			for (const Work& work : car.getWorks())
			{
				const Date& date = work.getDate();
				if (date.isEmpty() || date < begin || end < date)
				{
					continue;
				}
				if (work.getMaster().getInitials() == initials)
				{
					result.push_back({ car.getModel(), work });
				}
			}
		}
	}
	return result;
}
