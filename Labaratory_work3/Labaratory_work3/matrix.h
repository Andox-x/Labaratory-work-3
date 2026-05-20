#pragma once
#include <vector>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include <cstdlib>
#include <utility>
template <typename T>
class matrix: public std::vector<std::vector<T>>
{
	using mT = std::vector<std::vector<T>>;
	using vT = std::vector<T>;
private:
	size_t rows;
	size_t cols;
public:
	matrix(size_t _rows, size_t _cols);
	void input();
	void print() const;
	void comp_check() const;
	matrix& Gauss();
	void solution() const;
};

