#include "Exercise.h"

Exercise::Exercise(Matrix<int>& matrix, const Generator& generator) : matrix(matrix), generator(generator)
{
	this->matrix.fill(this->generator);
}

Exercise::~Exercise() = default;
