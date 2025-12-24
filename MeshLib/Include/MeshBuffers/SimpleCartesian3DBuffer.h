#pragma once
#include "pch.h"
#include "../IMeshBuffer.h"

/*
struct DescriptionArea3D {
	std::array<size_t, 6> points_indexes;
	double_t mu;
	double_t gamma;
	double_t sigma;
	DescriptionArea3D(const std::array<size_t, 6>& points_indexes, 
		double_t mu, double_t gamma, double_t sigma) {
		this->points_indexes = points_indexes;
		this->mu = mu;
		this->gamma = gamma;
		this->sigma = sigma;
	}
	~DescriptionArea3D() {};
};
*/

using field3D = std::pair<std::array<size_t, 6>, std::array<double_t, 3>>;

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