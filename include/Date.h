#pragma once
#include <string>

/**
* @brief Дата выполнения работы
*/
class Date
{
private:
	/**
	* @param day - день месяца
	*/
	int day;

	/**
	* @param month - номер месяца
	*/
	int month;

	/**
	* @param year - год
	*/
	int year;

public:
	/**
	* @brief Создаёт пустую дату для незавершённой работы
	*/
	Date();

	/**
	* @brief Задаёт и проверяет календарную дату
	* @param day - день месяца
	* @param month - номер месяца
	* @param year - год
	*/
	Date(const int day, const int month, const int year);

	/**
	* @brief Деструктор класса Date
	*/
	~Date() = default;

	/**
	* @brief Проверяет, задана ли дата
	* @return true, если дата не задана
	*/
	bool isEmpty() const;

	/**
	* @brief Сравнивает две даты
	* @param other - вторая дата
	* @return true, если текущая дата раньше второй
	*/
	bool operator < (const Date& other) const;

	/**
	* @brief Возвращает дату в виде строки
	* @return Дата в формате ДД.ММ.ГГГГ или пустая строка
	*/
	std::string toString() const;
};
