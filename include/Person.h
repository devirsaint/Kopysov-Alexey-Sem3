#pragma once
#include <string>

/**
* @brief Базовый класс мастера и клиента автосервиса
*/
class Person
{
private:
	/**
	* @brief ID следующего человека
	*/
	static int nextId;

	/**
	* @brief Уникальный идентификатор человека
	*/
	const int id;

	/**
	* @brief Инициалы человека
	*/
	std::string initials;

protected:
	/**
	* @brief Присваивает ID и задаёт инициалы
	* @param initials - инициалы человека
	*/
	explicit Person(const std::string& initials);

public:
	/**
	* @brief Виртуальный деструктор класса Person
	*/
	virtual ~Person() = default;

	/**
	* @brief Возвращает идентификатор человека
	* @return ID человека
	*/
	int getId() const;

	/**
	* @brief Возвращает инициалы человека
	* @return Инициалы человека
	*/
	const std::string& getInitials() const;
};
