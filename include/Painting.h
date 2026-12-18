#pragma once
#include "Service.h"

/**
* @brief Покраска автомобиля
*/
class Painting : public Service
{
public:
	/**
	* @brief Задаёт стоимость покраски автомобиля
	* @param price - цена услуги в рублях
	*/
	explicit Painting(const double price);

	/**
	* @brief Деструктор класса Painting
	*/
	~Painting() override = default;

	/**
	* @brief Возвращает название услуги
	* @return Название услуги
	*/
	std::string getName() const override;
};
