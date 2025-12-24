#pragma once
#include "pch.h"
#include "../IMeshBuffer.h"

/*
struct DescriptionArea2D {
	std::array<size_t, 4> points_indexes;
	double_t mu;
	double_t gamma;
	double_t sigma;
	DescriptionArea2D(const std::array<size_t, 4>& points_indexes, 
					  double_t mu, double_t gamma, double_t sigma) {
		this->points_indexes = points_indexes;
		this->mu = mu;
		this->gamma = gamma;
		this->sigma = sigma;
	}
	~DescriptionArea2D() {};
};
*/

using field2D = std::pair<std::array<size_t, 4>, std::array<double_t, 3>>;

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