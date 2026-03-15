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

/*
* first -> delimeters amount
* second -> delimeters coefficient
*/
using delimeters_info = std::pair<size_t, double>;

class IO_API EntireFieldBuffer {
private:
	std::vector<double> _r;
	std::vector<delimeters_info> _delims_r;

	std::vector<double> _z;
	std::vector<delimeters_info> _delims_z;

	std::vector<area2D> _areas;

	std::vector<border2D> _borders;

	EntireFieldBuffer(const std::vector<double>& r, const std::vector<delimeters_info>& delims_r
					, const std::vector<double>& z, const std::vector<delimeters_info>& delims_z
					, const std::vector<area2D>& areas , const std::vector<border2D>& borders) :
						_r(r), _delims_r(delims_r), _z(z), _delims_z(delims_z)
					 , _areas(areas), _borders(borders) {}

public:
	~EntireFieldBuffer() {};
	static auto create(const std::vector<double>& r, const std::vector<delimeters_info>& delims_r
					 , const std::vector<double>& z, const std::vector<delimeters_info>& delims_z
					 , const size_t& areas_amount, const std::vector<area2D>& areas
					 , const size_t& borders_amount, const std::vector<border2D>& borders) -> EntireFieldBuffer;

	inline auto r() const noexcept -> std::vector<double> { return _r; };
	auto delims_r() -> std::vector<delimeters_info> { return _delims_r; }

	auto z() -> std::vector<double> { return _z; }
	auto delims_z() -> std::vector<delimeters_info> { return _delims_z; }

	auto areas_amount() -> size_t { return _areas.size(); }
	auto areas() -> std::vector<area2D> { return _areas; }

	auto borders_amount() -> size_t { return _borders.size(); }
	auto borders() -> std::vector<border2D> { return _borders; }
};