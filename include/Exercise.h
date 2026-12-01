#pragma once
#include "Matrix.h"

/**
* @brief Абстрактный класс задания, использующий матрицу и генератор
*/
class Exercise
{
protected:
	/**
	* @param matrix - матрица, с которой работает задание
	*/
	Matrix<int>& matrix;

	/**
	* @param generator - генератор для заполнения матрицы
	*/
	const Generator& generator;

public:
	/**
	* @brief Создаёт задание и заполняет матрицу
	* @param matrix - обрабатываемая матрица
	* @param generator - генератор для заполнения матрицы
	*/
	Exercise(Matrix<int>& matrix, const Generator& generator);

	/**
	* @brief Виртуальный деструктор класса
	*/
	virtual ~Exercise();

	/**
	* @brief Выполняет задание над текущей матрицей
	*/
	virtual void solve() = 0;
};
