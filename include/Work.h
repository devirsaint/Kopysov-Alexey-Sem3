#pragma once
#include "Master.h"
#include "Date.h"

/**
* @brief Работа мастера над автомобилем
*/
class Work
{
private:
	/**
	* @param master - мастер, выполняющий работу
	*/
	Master master;

	/**
	* @param date - дата выполнения работы, если она завершена
	*/
	Date date;

public:
	/**
	* @brief Назначает работу мастеру
	* @param master - мастер автосервиса
	* @param date - дата выполнения работы
	*/
	explicit Work(const Master& master, const Date& date = Date());

	/**
	* @brief Деструктор класса Work
	*/
	~Work() = default;

	/**
	* @brief Возвращает мастера, которому поручена работа
	* @return Ссылка на мастера
	*/
	const Master& getMaster() const;

	/**
	* @brief Возвращает дату завершения работы
	* @return Дата выполнения работы или пустая дата
	*/
	const Date& getDate() const;
};
