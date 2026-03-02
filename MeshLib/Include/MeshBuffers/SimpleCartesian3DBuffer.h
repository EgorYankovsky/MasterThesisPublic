#pragma once
#include "../Interfaces/IMeshBuffer.h"

using field3D = std::pair<std::array<size_t, 6>, std::array<double_t, 3>>;

/*
* ----------------------------
*			Example:
* ----------------------------
*
* [Nodes x (node_x)] -40000.0 100.0 300.0 40000.0
* [Info about delimiters above x (delimiters_amount coefficient)] 15 0.625 10 1.0 15 1.6
* 
* [Nodes y (node_y)] -40000.0 -100.0 100.0 40000.0
* [Info about delimiters above y (delimiters_amount coefficient)] 15 0.625 10 1.0 15 1.6
* 
* [Nodes z (node_z)] -25000.0 -1500.0 -500.0 -400.0 -200.0 -100.0 0.0 25000.0
* [Info about delimiters above z (delimiters_amount coefficient)] 7 0.554 8 0.7246 4 0.8696 10 1.0 4 1.15 3 1.075 10 1.9
* 
* [Areas amount] 6
* [Areas description (x0 x_n y0 y_n z0 z_n mu_i(mu0 = 1,25663706127 * 10 **-6) gamma_i sigma_i)]
* 1 2 1 2 3 4 mu0 0.0 0.00000005
* 0 3 0 3 0 1 mu0 0.0 0.001
* 0 3 0 3 1 2 mu0 0.0 0.01
* 0 3 0 3 2 5 mu0 0.0 0.0667
* 0 3 0 3 5 6 mu0 0.0 0.0067
* 0 3 0 3 6 7 mu0 0.0 0.0
* 
* [Borders amount] 6
* [Borders info (borderType formula r0 r_k z_0 z_k)]
* 1 1 0 3 0 3 0 0
* 1 1 0 3 0 3 7 7
* 1 1 0 3 0 0 0 7
* 1 1 0 3 3 3 0 7
* 1 1 3 3 0 3 0 7
* 1 1 0 0 0 3 0 7
* ----------------------------
*		For direct task:
* ----------------------------

[Mesh type. Calculation of (entire field/anomaly)] anomaly
[System of axes (Cartesian/cylindrical/spherical)] Cartesian

*/

class SimpleCartesian3DBuffer final : public IMeshBuffer {
private:
	std::vector<double_t> _points_x;
	std::vector<std::pair<size_t, double_t>> _points_x_delimeters;
	
	std::vector<double_t> _points_y;
	std::vector<std::pair<size_t, double_t>> _points_y_delimeters;

	std::vector<double_t> _points_z;
	std::vector<std::pair<size_t, double_t>> _points_z_delimeters;

	size_t _areas_amount;
	std::vector<field3D> _areas;

	size_t _borders_amount;
	std::vector<std::array<size_t, 8>> _borders_indexes;
public:

	SimpleCartesian3DBuffer() :
		_points_x({}), _points_x_delimeters({}),
		_points_y({}), _points_y_delimeters({}),
		_points_z({}), _points_z_delimeters({}),
		_areas_amount(0), _areas({}), _borders_amount(0), _borders_indexes({}) {
	}

	SimpleCartesian3DBuffer(const std::vector<double_t>& points_x, const std::vector<std::pair<size_t, double_t>>& points_x_delimeters,
							const std::vector<double_t>& points_y, const std::vector<std::pair<size_t, double_t>>& points_y_delimeters,
							const std::vector<double_t>& points_z, const std::vector<std::pair<size_t, double_t>>& points_z_delimeters,
							size_t areas_amount, const std::vector<field3D>& areas, size_t borders_amount,
							const std::vector<std::array<size_t, 8>>& borders_indexes) :
							_points_x(points_x), _points_x_delimeters(points_x_delimeters),
							_points_y(points_y), _points_y_delimeters(points_y_delimeters),
							_points_z(points_z), _points_z_delimeters(points_z_delimeters),
							_areas_amount(areas_amount), _areas(areas), _borders_amount(borders_amount),
							_borders_indexes(borders_indexes) {	}


	~SimpleCartesian3DBuffer() {}


	inline auto points_x() const noexcept -> const std::vector<double_t>& { return _points_x; };
	inline auto points_x_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& {
		return _points_x_delimeters;
	};
	
	inline auto points_y() const noexcept -> const std::vector<double_t>& { return _points_y; };
	inline auto points_y_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& {
		return _points_y_delimeters;
	};

	inline auto points_z() const noexcept -> const std::vector<double_t>& { return _points_z; };
	inline auto points_z_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& {
		return _points_z_delimeters;
	};

	inline auto areas_amount() const noexcept -> size_t { return _areas_amount; }
	inline auto areas() const noexcept -> const std::vector<field3D>& { return _areas; }

	inline auto borders_amount() const noexcept -> size_t { return _borders_amount; }
	inline auto borders_indexes() const noexcept -> const std::vector<std::array<size_t, 8>>& { return _borders_indexes; };
};