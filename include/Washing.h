#pragma once
#include "Service.h"

/**
* @brief Мойка автомобиля
*/
class Washing : public Service
{
public:
	/**
	* @brief Задаёт стоимость мойки автомобиля
	* @param price - цена услуги в рублях
	*/
	explicit Washing(const double price);

	/**
	* @brief Деструктор класса Washing
	*/
	~Washing() override = default;

	/**
	* @brief Возвращает название услуги
	* @return Название услуги
	*/
	std::string getName() const override;
};
