#pragma once
#include "Service.h"

/**
* @brief Мастер автосервиса
*/
class Master
{
private:
	/**
	* @param initials - инициалы мастера
	*/
	std::string initials;

	/**
	* @param service - услуга, на которой специализируется мастер
	*/
	const Service& service;

public:
	/**
	* @brief Задаёт инициалы и специализацию мастера
	* @param initials - инициалы мастера
	* @param service - услуга мастера
	*/
	Master(const std::string& initials, const Service& service);

	/**
	* @brief Запрещает сохранять ссылку на временную услугу
	*/
	Master(const std::string& initials, const Service&& service) = delete;

	/**
	* @brief Деструктор класса Master
	*/
	~Master() = default;

	/**
	* @brief Возвращает инициалы мастера
	* @return Инициалы мастера
	*/
	const std::string& getInitials() const;

	/**
	* @brief Возвращает услугу, которую оказывает мастер
	* @return Ссылка на услугу
	*/
	const Service& getService() const;
};
