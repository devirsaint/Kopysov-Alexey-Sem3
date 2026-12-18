#pragma once
#include "Service.h"

/**
* @brief Химчистка автомобиля
*/
class DryCleaning : public Service
{
public:
	/**
	* @brief Задаёт стоимость химчистки автомобиля
	* @param price - цена услуги в рублях
	*/
	explicit DryCleaning(const double price);

	/**
	* @brief Деструктор класса DryCleaning
	*/
	~DryCleaning() override = default;

	/**
	* @brief Возвращает название услуги
	* @return Название услуги
	*/
	std::string getName() const override;
};
