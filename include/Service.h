#pragma once
#include <string>

/**
* @brief Абстрактный класс услуги автосервиса
*/
class Service
{
private:
	/**
	* @param price - цена услуги в рублях
	*/
	double price;

public:
	/**
	* @brief Задаёт цену услуги
	* @param price - цена услуги в рублях
	*/
	explicit Service(const double price);

	/**
	* @brief Виртуальный деструктор класса
	*/
	virtual ~Service() = default;

	/**
	* @brief Возвращает название услуги
	* @return Название услуги
	*/
	virtual std::string getName() const = 0;

	/**
	* @brief Возвращает цену услуги
	* @return Цена в рублях
	*/
	double getPrice() const;
};
