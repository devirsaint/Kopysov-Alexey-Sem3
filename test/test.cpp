#include <gtest/gtest.h>
#include "CarService.h"
#include "ServiceCatalog.h"

TEST(Service, NamesAndPrices)
{
	const ServiceCatalog services({ Repair(15000) }, { Painting(10000) }, { Washing(1500) },
		{ DryCleaning(5000) }, { Tuning(20000) });
	const std::vector<std::string> names{ "Ремонт", "Покраска", "Мойка", "Химчистка", "Тюнинг" };
	const std::vector<double> prices{ 15000, 10000, 1500, 5000, 20000 };

	ASSERT_EQ(services.size(), names.size());
	for (std::size_t i = 0; i < services.size(); ++i)
	{
		const Service& service = services[i];
		EXPECT_EQ(service.getName(), names[i]);
		EXPECT_DOUBLE_EQ(service.getPrice(), prices[i]);
	}
}

TEST(Service, NegativePrice)
{
	EXPECT_THROW(Repair(-1), std::invalid_argument);
}

TEST(Car, SeveralServices)
{
	const Repair repair(15000);
	const Washing washing(1500);
	const Master mechanic("А.А.А.", repair);
	const Master washer("В.С.И.", washing);
	const Car car("Kia Sportage", { Work(mechanic, Date(1, 12, 2026)), Work(washer) });

	EXPECT_EQ(car.getModel(), "Kia Sportage");
	ASSERT_EQ(car.getWorks().size(), 2u);
	EXPECT_EQ(car.getWorks()[0].getMaster().getService().getName(), "Ремонт");
	EXPECT_EQ(car.getWorks()[1].getMaster().getService().getName(), "Мойка");
	EXPECT_DOUBLE_EQ(car.getCost(), 16500);
}

TEST(CarService, ReportByMasterAndDay)
{
	const Repair repair(15000);
	const Master first("А.А.А.", repair);
	const Master second("А.А.А.", repair);
	const Date date(1, 12, 2026);
	const Car car("Kia Sportage", { Work(first, date), Work(second, date), Work(first) });

	const CarService shop({ Client("И.С.А.", { car }) });
	const std::vector<CarService::ReportEntry> works = shop.getCompletedWorks(first.getId(), date, date);
	ASSERT_EQ(works.size(), 1u);
	EXPECT_EQ(works.front().work.getMaster().getId(), first.getId());
	EXPECT_EQ(works.front().work.getDate().toString(), date.toString());
	EXPECT_TRUE(shop.getCompletedWorks(0, date, date).empty());
	const std::vector<CarService::ReportEntry> other = shop.getCompletedWorks(second.getId(), date, date);
	ASSERT_EQ(other.size(), 1u);
	EXPECT_EQ(other.front().work.getMaster().getId(), second.getId());
}

TEST(CarService, ReportByMonthQuarterAndYear)
{
	const Painting painting(10000);
	const Master painter("А.Б.А.", painting);
	const Car car("BMW M5", {
		Work(painter, Date(31, 12, 2025)),
		Work(painter, Date(1, 1, 2026)),
		Work(painter, Date(1, 10, 2026)),
		Work(painter, Date(1, 12, 2026)),
		Work(painter, Date(31, 12, 2026)),
		Work(painter, Date(1, 1, 2027)),
		Work(painter)
	});

	const CarService shop({ Client("И.С.А.", { car }) });
	const Date end(31, 12, 2026);
	EXPECT_EQ(shop.getCompletedWorks(painter.getId(), Date(1, 12, 2026), end).size(), 2u);
	EXPECT_EQ(shop.getCompletedWorks(painter.getId(), Date(1, 10, 2026), end).size(), 3u);
	EXPECT_EQ(shop.getCompletedWorks(painter.getId(), Date(1, 1, 2026), end).size(), 4u);
}

TEST(CarService, InvalidDates)
{
	const Washing washing(1500);
	const Master washer("В.С.И.", washing);
	const Car car("Audi A6", { Work(washer) });
	const CarService shop({ Client("И.С.А.", { car }) });
	EXPECT_THROW(Work(washer, Date(29, 2, 2026)), std::invalid_argument);
	EXPECT_THROW(shop.getCompletedWorks(washer.getId(), Date(1, 3, 2026), Date(1, 2, 2026)), std::invalid_argument);
	EXPECT_THROW(shop.getCompletedWorks(washer.getId(), Date(31, 4, 2026), Date(1, 5, 2026)), std::invalid_argument);
}

TEST(Client, SeveralCarsAndDiscount)
{
	const Repair repair(15000);
	const Washing washing(1500);
	const Master mechanic("А.А.А.", repair);
	const Master washer("В.С.И.", washing);
	const Car kia("Kia Sportage", { Work(mechanic, Date(1, 12, 2026)), Work(washer) });
	const Car bmw("BMW M5", { Work(mechanic, Date(5, 12, 2026)) });
	const Client client("И.С.А.", { kia, bmw }, 10);

	EXPECT_EQ(client.getInitials(), "И.С.А.");
	ASSERT_EQ(client.getCars().size(), 2u);
	EXPECT_EQ(client.getCars()[0].getModel(), "Kia Sportage");
	EXPECT_EQ(client.getCars()[1].getModel(), "BMW M5");
	EXPECT_DOUBLE_EQ(client.getDiscount(), 10);
	EXPECT_DOUBLE_EQ(client.getCost(), 28350);
	const CarService shop({ client });
	const std::vector<CarService::ReportEntry> works = shop.getCompletedWorks(mechanic.getId(), Date(1, 12, 2026), Date(5, 12, 2026));
	ASSERT_EQ(works.size(), 2u);
	EXPECT_EQ(works[0].model, "Kia Sportage");
	EXPECT_EQ(works[1].model, "BMW M5");
}

TEST(Client, WithoutDiscount)
{
	const DryCleaning cleaning(5000);
	const Master cleaner("Д.Н.В.", cleaning);
	const Car car("Audi A6", { Work(cleaner) });
	const Client client("М.О.В.", { car });

	EXPECT_DOUBLE_EQ(client.getDiscount(), 0);
	EXPECT_DOUBLE_EQ(client.getCost(), 5000);
}

TEST(Client, DiscountLimits)
{
	const Tuning tuning(20000);
	const Master tuner("Е.М.П.", tuning);
	const Car car("BMW M5", { Work(tuner) });

	EXPECT_DOUBLE_EQ(Client("И.С.А.", { car }, 100).getCost(), 0);
	EXPECT_THROW(Client("И.С.А.", { car }, -1), std::invalid_argument);
	EXPECT_THROW(Client("И.С.А.", { car }, 101), std::invalid_argument);
}

TEST(CarService, SameModelDifferentOwners)
{
	const Repair repair(15000);
	const Washing washing(1500);
	const Master mechanic("А.А.А.", repair);
	const Master washer("В.С.И.", washing);
	const Car first("Kia Sportage", { Work(mechanic) });
	const Car second("Kia Sportage", { Work(washer) });
	const Car audi("Audi A6", { Work(washer) });
	const Client firstOwner("И.С.А.", { first, audi });
	const Client secondOwner("И.С.А.", { second });
	const CarService shop({ firstOwner, secondOwner });

	ASSERT_EQ(shop.getClients().size(), 2u);
	const std::vector<std::string> models{ "Kia Sportage", "Audi A6", "Kia Sportage" };
	EXPECT_EQ(shop.getCarModels(), models);
	const std::vector<CarService::CarInfo> cars = shop.findCars("Kia Sportage");
	ASSERT_EQ(cars.size(), 2u);
	EXPECT_EQ(cars[0].ownerId, firstOwner.getId());
	EXPECT_DOUBLE_EQ(cars[0].car.getCost(), 15000);
	EXPECT_EQ(cars[1].ownerId, secondOwner.getId());
	EXPECT_NE(cars[0].ownerId, cars[1].ownerId);
	EXPECT_DOUBLE_EQ(cars[1].car.getCost(), 1500);
	EXPECT_TRUE(shop.findCars("BMW M5").empty());
}

TEST(CarService, ReportForSeveralClients)
{
	const Repair repair(15000);
	const Master mechanic("А.А.А.", repair);
	const Date begin(1, 12, 2026);
	const Date end(5, 12, 2026);
	const Car kia("Kia Sportage", { Work(mechanic, begin) });
	const Car audi("Audi A6", { Work(mechanic, end), Work(mechanic) });
	const CarService shop({ Client("И.С.А.", { kia }), Client("М.О.В.", { audi }) });

	const std::vector<CarService::ReportEntry> report = shop.getCompletedWorks(mechanic.getId(), begin, end);
	ASSERT_EQ(report.size(), 2u);
	EXPECT_EQ(report[0].model, "Kia Sportage");
	EXPECT_EQ(report[0].work.getDate().toString(), begin.toString());
	EXPECT_EQ(report[1].model, "Audi A6");
	EXPECT_EQ(report[1].work.getDate().toString(), end.toString());
}

TEST(CarService, Empty)
{
	const CarService shop({});
	EXPECT_TRUE(shop.getCarModels().empty());
	EXPECT_TRUE(shop.findCars("Kia Sportage").empty());
	const Date date(1, 12, 2026);
	EXPECT_TRUE(shop.getCompletedWorks(1, date, date).empty());
	EXPECT_THROW(shop.getCompletedWorks(1, date, Date(30, 11, 2026)), std::invalid_argument);
}

TEST(Person, UniqueIdsAndCopies)
{
	const Repair repair(15000);
	const Master master("А.А.А.", repair);
	const Client client("А.А.А.", {});
	const Person& employee = master;
	const Person& owner = client;
	EXPECT_NE(employee.getId(), owner.getId());
	EXPECT_EQ(employee.getInitials(), owner.getInitials());
	EXPECT_EQ(Work(master).getMaster().getId(), employee.getId());
}

TEST(CarService, ClientsWithSameInitials)
{
	const Washing washing(1500);
	const Master washer("В.С.И.", washing);
	const Car kia("Kia Sportage", { Work(washer) });
	const Client first("И.С.А.", { kia }, 10);
	const Client second("И.С.А.", { kia });
	const CarService shop({ first, second });

	EXPECT_DOUBLE_EQ(shop.getClientById(first.getId()).getCost(), 1350);
	EXPECT_DOUBLE_EQ(shop.getClientById(second.getId()).getCost(), 1500);
	EXPECT_THROW(shop.getClientById(washer.getId()), std::out_of_range);
}

TEST(Master, ServiceReference)
{
	const Repair repair(15000);
	const Master mechanic("А.А.А.", repair);
	const Master copy = mechanic;
	EXPECT_EQ(&copy.getService(), &repair);
	EXPECT_DOUBLE_EQ(copy.getService().getPrice(), 15000);
}

TEST(ServiceCatalog, IndexAndEmptyGroups)
{
	const ServiceCatalog services({ Repair(5000), Repair(15000) }, {}, { Washing(1500) }, {}, {});
	ASSERT_EQ(services.size(), 3u);
	EXPECT_DOUBLE_EQ(services[0].getPrice(), 5000);
	EXPECT_DOUBLE_EQ(services[1].getPrice(), 15000);
	EXPECT_EQ(services[2].getName(), "Мойка");
	EXPECT_THROW(services[3], std::out_of_range);

	const ServiceCatalog empty({}, {}, {}, {}, {});
	EXPECT_EQ(empty.size(), 0u);
	EXPECT_THROW(empty[0], std::out_of_range);
}

TEST(Date, Calendar)
{
	EXPECT_EQ(Date(29, 2, 2000).toString(), "29.02.2000");
	EXPECT_EQ(Date(29, 2, 2024).toString(), "29.02.2024");
	EXPECT_EQ(Date(3, 5, 2026).toString(), "03.05.2026");
	EXPECT_THROW(Date(29, 2, 1900), std::invalid_argument);
	EXPECT_THROW(Date(31, 4, 2026), std::invalid_argument);
	EXPECT_THROW(Date(0, 3, 2026), std::invalid_argument);
	EXPECT_THROW(Date(1, 13, 2026), std::invalid_argument);
	EXPECT_THROW(Date(1, 1, 0), std::invalid_argument);
	EXPECT_TRUE(Date(31, 12, 2025) < Date(1, 1, 2026));
	EXPECT_TRUE(Date(30, 11, 2026) < Date(1, 12, 2026));
}

TEST(Date, EmptyDate)
{
	const Date empty;
	EXPECT_TRUE(empty.isEmpty());
	EXPECT_TRUE(empty.toString().empty());
	const CarService shop({});
	EXPECT_THROW(shop.getCompletedWorks(1, empty, Date(1, 12, 2026)), std::invalid_argument);
}
