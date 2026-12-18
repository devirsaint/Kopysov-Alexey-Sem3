#pragma once
#include "Service.h"

/**
* @brief Тюнинг автомобиля
*/
class Tuning : public Service
{
public:
	/**
	* @brief Задаёт стоимость тюнинга автомобиля
	* @param price - цена услуги в рублях
	*/
	explicit Tuning(const double price);

	/**
	* @brief Деструктор класса Tuning
	*/
	~Tuning() override = default;

	/**
	* @brief Возвращает название услуги
	* @return Название услуги
	*/
	std::string getName() const override;
};
