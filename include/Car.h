#pragma once
#include "Work.h"
#include <vector>

/**
* @brief Автомобиль в автосервисе
*/
class Car
{
private:
	/**
	* @param model - марка и модель автомобиля
	*/
	std::string model;

	/**
	* @param works - работы по обслуживанию автомобиля
	*/
	std::vector<Work> works;

public:
	/**
	* @brief Задаёт автомобиль и список работ
	* @param model - марка и модель автомобиля
	* @param works - работы по обслуживанию автомобиля
	*/
	Car(const std::string& model, const std::vector<Work>& works);

	/**
	* @brief Деструктор класса Car
	*/
	~Car() = default;

	/**
	* @brief Возвращает марку и модель автомобиля
	* @return Марка и модель
	*/
	const std::string& getModel() const;

	/**
	* @brief Возвращает список работ по автомобилю
	* @return Ссылка на список работ
	*/
	const std::vector<Work>& getWorks() const;

	/**
	* @brief Рассчитывает стоимость обслуживания автомобиля
	* @return Сумма цен всех услуг
	*/
	double getCost() const;
};
