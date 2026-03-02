#pragma once
#include "../Interfaces/IMeshBuffer.h"

using field2D = std::pair<std::array<size_t, 4>, std::array<double_t, 3>>;

/*
* ----------------------------
*			Example:
* ----------------------------
* 
* [Nodes x (node_r)] 0.001 56569.0
* [Info about delimiters above x (delimiters_amount coefficient)] 250 1.0726
* 
* [Nodes z (node_z)] -25000.0 -1500.0 -500.0 -100.0 0.0 25000.0
* [Info about delimiters above z (delimiters_amount coefficient)] 53 0.9425 15 0.9661 20 0.8849 25 1.0 70 1.095
* 
* [Areas amount] 5
* [Areas description (r0 r_n z0 z_n mu_i(mu0 = 1,25663706127 * 10 **-6) gamma_i sigma_i)]
* 0 1 0 1 mu0 0.0 0.001
* 0 1 1 2 mu0 0.0 0.01
* 0 1 2 3 mu0 0.0 0.0667
* 0 1 3 4 mu0 0.0 0.0067
* 0 1 4 5 mu0 0.0 0.0
* 
* [Borders amount] 4
* [Borders info (borderType formula r0 r_k z_0 z_k)]
* 1 1 0 1 0 0
* 1 1 0 1 5 5
* 1 1 0 0 0 5
* 1 1 1 1 0 5
* ----------------------------
*		For direct task:
* ----------------------------

[Mesh type. Calculation of (entire field/anomaly)] entire field
[System of axes (Cartesian/cylindrical/spherical)] cylindrical


*/


class SimpleCylindrical2DBuffer final : public IMeshBuffer {
private:
	std::vector<double_t> _points_r;
	std::vector<std::pair<size_t, double_t>> _points_r_delimeters;

	std::vector<double_t> _points_z;
	std::vector<std::pair<size_t, double_t>> _points_z_delimeters;

	size_t _areas_amount;
	std::vector<field2D> _areas;

	size_t _borders_amount;
	std::vector<std::array<size_t, 6>> _borders_indexes;
public:
	
	SimpleCylindrical2DBuffer() : 
		_points_r({}), _points_r_delimeters({}),
		_points_z({}), _points_z_delimeters({}),
		_areas_amount(0), _areas({}), _borders_amount(0), _borders_indexes({}) {}
	
	SimpleCylindrical2DBuffer(const std::vector<double_t>& points_r, const std::vector<std::pair<size_t, double_t>>& points_r_delimeters,
							  const std::vector<double_t>& points_z, const std::vector<std::pair<size_t, double_t>>& points_z_delimeters,
							  size_t areas_amount, const std::vector<field2D>& areas, size_t borders_amount, 
							  const std::vector<std::array<size_t, 6>>& borders_indexes) :
							  _points_r(points_r), _points_r_delimeters(points_r_delimeters),
							  _points_z(points_z), _points_z_delimeters(points_z_delimeters),
							  _areas_amount(areas_amount), _areas(areas), _borders_amount(borders_amount), 
							  _borders_indexes(borders_indexes) {}
	
	
	~SimpleCylindrical2DBuffer() {}


	inline auto points_r() const noexcept -> const std::vector<double_t>& { return _points_r; };
	inline auto points_r_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& 
		{ return _points_r_delimeters; };
	
	inline auto points_z() const noexcept -> const std::vector<double_t>& { return _points_z; };
	inline auto points_z_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& 
		{ return _points_z_delimeters; };
	
	inline auto areas_amount() const noexcept -> size_t { return _areas_amount; }
	inline auto areas() const noexcept -> const std::vector<field2D>& { return _areas; }

	inline auto borders_amount() const noexcept -> size_t { return _borders_amount; }
	inline auto borders_indexes() const noexcept -> const std::vector<std::array<size_t, 6>>& { return _borders_indexes; };
};