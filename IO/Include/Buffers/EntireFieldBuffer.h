#pragma once

#include <vector>
#include <array>

#include "IOImport.h"

/*
* [0] =>
*       [0] -> r0
*       [1] -> r1
*       [2] -> z0
*       [3] -> z1
* [1] -> mu
* [2] -> gamma
* [3] -> sigma
*/
using area2D = std::tuple<std::array<size_t, 4>, double, double, double>;

/*
* [0] -> border type
* [1] -> formula num
* [2] -> pr0
* [3] -> prk
* [4] -> pz0
* [5] -> pzk
*/
using border2D = std::array<size_t, 6>;

class IO_API EntireFieldBuffer {
private:
	std::vector<double> _r;
	std::vector<std::pair<size_t, double>> _delims_r;

	std::vector<double> _z;
	std::vector<std::pair<size_t, double>> _delims_z;

	size_t _areas_amount;
	std::vector<area2D> _areas;

	size_t _borders_amount;
	std::vector<border2D> _borders;

	EntireFieldBuffer(const std::vector<double>& r, const std::vector<std::pair<size_t, double>>& delims_r
					, const std::vector<double>& z, const std::vector<std::pair<size_t, double>>& delims_z
					, const size_t& areas_amount, const std::vector<area2D>& areas
					, const size_t& borders_amount, const std::vector<border2D>& borders) :
						_r(r), _delims_r(delims_r), _z(z), _delims_z(delims_z)
					 , _areas_amount(areas_amount), _areas(areas)
					 , _borders_amount(borders_amount), _borders(borders) {}

public:
	~EntireFieldBuffer() {};
	static auto create(const std::vector<double>& r, const std::pair<size_t, double>& delims_r
					 , const std::vector<double>& z, const std::pair<size_t, double>& delims_z
					 , const size_t& areas_amount, const std::vector<area2D>& areas
					 , const size_t& borders_amount, const std::vector<border2D>& borders) -> EntireFieldBuffer;



};