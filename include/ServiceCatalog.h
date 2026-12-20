#pragma once
#include "Repair.h"
#include "Painting.h"
#include "Washing.h"
#include "DryCleaning.h"
#include "Tuning.h"
#include <cstddef>
#include <vector>

/**
* @brief Каталог услуг автосервиса
*/
class ServiceCatalog
{
private:
	/**
	* @param repairs - услуги по ремонту
	*/
	std::vector<Repair> repairs;

	/**
	* @param paintings - услуги по покраске
	*/
	std::vector<Painting> paintings;

	/**
	* @param washings - услуги по мойке
	*/
	std::vector<Washing> washings;

	/**
	* @param cleanings - услуги по химчистке
	*/
	std::vector<DryCleaning> cleanings;

	/**
	* @param tunings - услуги по тюнингу
	*/
	std::vector<Tuning> tunings;

public:
	/**
	* @brief Создаёт каталог из списков услуг
	* @param repairs - ремонт
	* @param paintings - покраска
	* @param washings - мойка
	* @param cleanings - химчистка
	* @param tunings - тюнинг
	*/
	ServiceCatalog(const std::vector<Repair>& repairs, const std::vector<Painting>& paintings,
		const std::vector<Washing>& washings, const std::vector<DryCleaning>& cleanings,
		const std::vector<Tuning>& tunings);

	/**
	* @brief Деструктор класса ServiceCatalog
	*/
	~ServiceCatalog() = default;

	/**
	* @brief Возвращает количество услуг в каталоге
	* @return Общее количество услуг
	*/
	std::size_t size() const;

	/**
	* @brief Возвращает услугу по индексу в общем списке
	* @param index - индекс услуги, начиная с нуля
	* @return Ссылка на услугу
	*/
	const Service& operator [] (const std::size_t index) const;
};
