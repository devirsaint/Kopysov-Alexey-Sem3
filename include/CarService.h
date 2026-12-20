#pragma once
#include "Client.h"

/**
* @brief Клиенты автосервиса и работы по их автомобилям
*/
class CarService
{
private:
	/**
	* @param clients - клиенты автосервиса
	*/
	std::vector<Client> clients;

public:
	/**
	* @brief Найденный автомобиль и ID его владельца
	*/
	struct CarInfo
	{
		int ownerId;
		Car car;
	};

	/**
	* @brief Строка отчёта о выполненной работе
	*/
	struct ReportEntry
	{
		std::string model;
		Work work;
	};

	/**
	* @brief Задаёт список клиентов автосервиса
	* @param clients - клиенты и их автомобили
	*/
	explicit CarService(const std::vector<Client>& clients);

	/**
	* @brief Деструктор класса CarService
	*/
	~CarService() = default;

	/**
	* @brief Возвращает клиентов автосервиса
	* @return Ссылка на список клиентов
	*/
	const std::vector<Client>& getClients() const;

	/**
	* @brief Находит клиента по ID
	* @param clientId - идентификатор клиента
	* @return Ссылка на клиента
	*/
	const Client& getClientById(const int clientId) const;

	/**
	* @brief Возвращает список машин в автосервисе
	* @return Марки и модели автомобилей
	*/
	std::vector<std::string> getCarModels() const;

	/**
	* @brief Ищет автомобили по марке и модели
	* @param model - марка и модель автомобиля
	* @return ID владельца и автомобиль для каждого совпадения
	*/
	std::vector<CarInfo> findCars(const std::string& model) const;

	/**
	* @brief Находит выполненные мастером работы за указанный период
	* @param masterId - идентификатор мастера
	* @param begin - первый день периода
	* @param end - последний день периода
	* @return Модель автомобиля и выполненная работа для каждой записи отчёта
	*/
	std::vector<ReportEntry> getCompletedWorks(const int masterId,
		const Date& begin, const Date& end) const;
};
