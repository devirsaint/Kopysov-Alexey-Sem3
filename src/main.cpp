#include <exception>
#include <iostream>
#include <stdexcept>

#include "CarService.h"
#include "ServiceCatalog.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

/**
* @brief Считывает строку с клавиатуры
* @return Введённая строка
*/
std::string getString();

/**
* @brief Считывает дату и проверяет её корректность
* @return Введённая дата
*/
Date getDate();

/**
* @brief Выводит название и цену услуги
* @param service - услуга автосервиса
*/
void printService(const Service& service);

/**
* @brief Выводит список машин и услуги для выбранного автомобиля
* @param carService - автосервис
*/
void printCars(const CarService& carService);

/**
* @brief Выводит работы мастера за указанный период
* @param carService - автосервис
*/
void printReport(const CarService& carService);

/**
* @brief Точка входа в программу, демонстрирует работу автосервиса
* @return 0 если программа выполнена корректно, иначе 1
*/
int main()
{
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#endif
	try
	{
		const Repair repair(15000);
		const Painting painting(10000);
		const Washing washing(1500);
		const DryCleaning cleaning(5000);
		const Tuning tuning(20000);
		const ServiceCatalog services({ repair }, { painting }, { washing }, { cleaning }, { tuning });

		const Master mechanic("А.А.А.", repair);
		const Master painter("А.Б.А.", painting);
		const Master washer("В.С.И.", washing);
		const Master cleaner("Д.Н.В.", cleaning);
		const Master tuner("Е.М.П.", tuning);

		const Car kia("Kia Sportage", { Work(mechanic, Date(1, 12, 2026)), Work(washer, Date(2, 12, 2026)) });
		const Car bmw("BMW M5", { Work(painter, Date(3, 12, 2026)), Work(tuner) });
		const Car audi("Audi A6", { Work(mechanic, Date(5, 12, 2026)), Work(cleaner, Date(6, 12, 2026)) });
		const Car mercedes("Mercedes-Benz E200", { Work(washer, Date(30, 11, 2026)), Work(painter) });

		const CarService carService({
			Client("И.С.А.", { kia, bmw }, 10),
			Client("М.О.В.", { audi }),
			Client("П.В.С.", { mercedes })
		});

		std::cout << "Вариант 14. Автосервис\n\nУслуги автосервиса:\n";
		for (std::size_t i = 0; i < services.size(); ++i)
		{
			const Service& service = services[i];
			printService(service);
		}

		printCars(carService);

		std::cout << "\nМастера: " << mechanic.getInitials() << ", " << painter.getInitials() << ", "
			<< washer.getInitials() << ", " << cleaner.getInitials() << ", " << tuner.getInitials() << '\n';
		printReport(carService);

		std::cout << "\nСтоимость обслуживания клиентов:\n";
		for (const Client& client : carService.getClients())
		{
			std::cout << client.getInitials() << ", скидка " << client.getDiscount() << "% — "
				<< client.getCost() << " руб.\n";
		}
	}
	catch (const std::exception& error)
	{
		std::cerr << "Ошибка: " << error.what() << '\n';
		return 1;
	}
	return 0;
}

std::string getString()
{
	std::string value;
	if (!std::getline(std::cin, value) || value.empty())
	{
		throw std::runtime_error("Ошибка ввода строки");
	}
	return value;
}

Date getDate()
{
	const std::string text = getString();
	if (text.size() != 10 || text[2] != '.' || text[5] != '.')
	{
		throw std::invalid_argument("Введите дату в формате ДД.ММ.ГГГГ");
	}

	for (std::size_t i = 0; i < text.size(); ++i)
	{
		if (i != 2 && i != 5 && (text[i] < '0' || text[i] > '9'))
		{
			throw std::invalid_argument("Неверная дата");
		}
	}
	const int day = std::stoi(text.substr(0, 2));
	const int month = std::stoi(text.substr(3, 2));
	const int year = std::stoi(text.substr(6, 4));
	return Date(day, month, year);
}

void printService(const Service& service)
{
	std::cout << service.getName() << " — " << service.getPrice() << " руб.\n";
}

void printCars(const CarService& carService)
{
	std::cout << "\nАвтомобили в автосервисе:\n";
	for (const std::string& model : carService.getCarModels())
	{
		std::cout << model << '\n';
	}

	std::cout << "\nВведите марку и модель автомобиля: ";
	const std::vector<CarService::CarInfo> cars = carService.findCars(getString());
	if (cars.empty())
	{
		std::cout << "Автомобиль не найден\n";
	}
	for (const CarService::CarInfo& info : cars)
	{
		std::cout << "Владелец: " << info.owner << '\n';
		std::cout << "Услуги для " << info.car.getModel() << ":\n";
		for (const Work& work : info.car.getWorks())
		{
			printService(work.getMaster().getService());
		}
	}
}

void printReport(const CarService& carService)
{
	std::cout << "Введите инициалы мастера: ";
	const std::string initials = getString();
	std::cout << "Введите начало периода (ДД.ММ.ГГГГ): ";
	const Date begin = getDate();
	std::cout << "Введите конец периода (ДД.ММ.ГГГГ): ";
	const Date end = getDate();
	const std::vector<CarService::ReportEntry> report = carService.getCompletedWorks(initials, begin, end);
	if (report.empty())
	{
		std::cout << "Нет выполненных работ\n";
	}
	else
	{
		std::cout << "\nРаботы мастера " << initials << " за указанный период:\n";
		for (const CarService::ReportEntry& entry : report)
		{
			const Service& service = entry.work.getMaster().getService();
			std::cout << entry.work.getDate().toString() << " — " << entry.model << " — " << service.getName() << '\n';
		}
	}
}
