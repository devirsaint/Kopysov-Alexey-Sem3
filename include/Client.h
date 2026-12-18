#pragma once
#include "Car.h"

/**
* @brief Клиент автосервиса
*/
class Client
{
private:
	/**
	* @param initials - инициалы клиента
	*/
	std::string initials;

	/**
	* @param cars - автомобили клиента
	*/
	std::vector<Car> cars;

	/**
	* @param discount - скидка постоянного клиента в процентах
	*/
	double discount;

public:
	/**
	* @brief Задаёт инициалы клиента, его автомобили и скидку
	* @param initials - инициалы клиента
	* @param cars - автомобили клиента
	* @param discount - скидка в процентах
	*/
	Client(const std::string& initials, const std::vector<Car>& cars, const double discount = 0);

	/**
	* @brief Деструктор класса Client
	*/
	~Client() = default;

	/**
	* @brief Возвращает инициалы клиента
	* @return Инициалы клиента
	*/
	const std::string& getInitials() const;

	/**
	* @brief Возвращает автомобили клиента
	* @return Ссылка на список автомобилей
	*/
	const std::vector<Car>& getCars() const;

	/**
	* @brief Возвращает скидку клиента
	* @return Скидка в процентах
	*/
	double getDiscount() const;

	/**
	* @brief Рассчитывает стоимость обслуживания всех автомобилей клиента
	* @return Стоимость услуг с учётом скидки
	*/
	double getCost() const;
};
