#include <exception>
#include <iostream>
#include <stdexcept>

#include "ConstantGenerator.h"
#include "IStreamGenerator.h"
#include "RandomGenerator.h"
#include "Task1.h"
#include "Task2.h"
#include "ZeroGenerator.h"

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

/**
* @brief Способы заполнения матрицы
*/
enum class FillMethod
{
	Random = 1,
	Keyboard,
	Zero,
	Constant
};

/**
* @brief Считывает целое число с клавиатуры с проверкой ввода
* @return Считанное число типа int
*/
int getNumber();

/**
* @brief Выполняет оба задания с выбранным генератором
* @param rows - число строк матрицы
* @param columns - число столбцов матрицы
* @param generator - генератор для заполнения матриц
*/
void runTasks(const std::size_t rows, const std::size_t columns, const Generator& generator);

/**
* @brief Выбирает способ заполнения и запускает задания
* @param rows - число строк матрицы
* @param columns - число столбцов матрицы
*/
void chooseFillMethod(const std::size_t rows, const std::size_t columns);

/**
* @brief Точка входа в программу, демонстрирует работу с матрицей
* @return 0 если программа выполнена корректно, иначе 1
*/
int main()
{
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#endif
	try
	{
		std::cout << "Вариант 14. Двумерный массив\nВведите количество строк и столбцов: ";
		const int rows = getNumber();
		const int columns = getNumber();
		if (rows <= 0 || columns <= 0)
		{
			throw std::invalid_argument("Размеры матрицы должны быть положительными");
		}
		chooseFillMethod(static_cast<std::size_t>(rows), static_cast<std::size_t>(columns));
	}
	catch (const std::exception& error)
	{
		std::cerr << "Ошибка: " << error.what() << '\n';
		return 1;
	}
	return 0;
}

int getNumber()
{
	IStreamGenerator input(std::cin);
	return input.generate();
}

void runTasks(const std::size_t rows, const std::size_t columns, const Generator& generator)
{
	Matrix<int> firstMatrix(rows, columns);
	std::cout << "\nЗаполнение матрицы для задания 1\n";
	Task1 first(firstMatrix, generator);
	std::cout << "Исходная матрица:\n" << firstMatrix.toString() << '\n';
	const Matrix<int> original(firstMatrix);
	first.solve();
	std::cout << "Нечётные элементы заменены нулями:\n" << firstMatrix.toString() << '\n';

	Matrix<int> secondMatrix(rows, columns);
	std::cout << "\nЗаполнение матрицы для задания 2\n";
	Task2 second(secondMatrix, generator);
	std::cout << "Исходная матрица:\n" << secondMatrix.toString() << '\n';
	second.solve();
	std::cout << "После столбцов с нулём вставлен первый столбец:\n" << secondMatrix.toString() << '\n';

	std::cout << "\nВведите количество позиций для сдвига матрицы из задания 1: ";
	const int count = getNumber();
	if (count < 0)
	{
		throw std::invalid_argument("Количество позиций сдвига не может быть отрицательным");
	}
	const std::size_t shift = static_cast<std::size_t>(count);
	std::cout << "Сдвиг исходной матрицы влево:\n" << (original << shift).toString() << '\n';
	std::cout << "Сдвиг исходной матрицы вправо:\n" << (original >> shift).toString() << '\n';
}

void chooseFillMethod(const std::size_t rows, const std::size_t columns)
{
	std::cout << "Способ заполнения:\n"
		<< static_cast<int>(FillMethod::Random) << " — случайные числа\n"
		<< static_cast<int>(FillMethod::Keyboard) << " — ввод с клавиатуры\n"
		<< static_cast<int>(FillMethod::Zero) << " — нули\n"
		<< static_cast<int>(FillMethod::Constant) << " — постоянное значение\nВаш выбор: ";
	const FillMethod method = static_cast<FillMethod>(getNumber());
	switch (method)
	{
	case FillMethod::Random:
	{
		std::cout << "Введите минимум и максимум диапазона: ";
		const int min = getNumber();
		const int max = getNumber();
		const RandomGenerator generator(min, max);
		runTasks(rows, columns, generator);
		break;
	}
	case FillMethod::Keyboard:
	{
		std::cout << "Вводите элементы каждой матрицы по строкам\n";
		const IStreamGenerator generator(std::cin);
		runTasks(rows, columns, generator);
		break;
	}
	case FillMethod::Zero:
	{
		const ZeroGenerator generator;
		runTasks(rows, columns, generator);
		break;
	}
	case FillMethod::Constant:
	{
		std::cout << "Введите постоянное значение: ";
		const ConstantGenerator generator(getNumber());
		runTasks(rows, columns, generator);
		break;
	}
	default:
		throw std::invalid_argument("Нет такого способа заполнения");
	}
}
