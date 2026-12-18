#pragma once
#include "Service.h"

/**
* @brief Ремонт автомобиля
*/
class Repair : public Service
{
public:
	/**
	* @brief Задаёт стоимость ремонта автомобиля
	* @param price - цена услуги в рублях
	*/
	explicit Repair(const double price);

	/**
	* @brief Деструктор класса Repair
	*/
	~Repair() override = default;

	/**
	* @brief Возвращает название услуги
	* @return Название услуги
	*/
	std::string getName() const override;
};
