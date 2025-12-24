#pragma once
#include "pch.h"
#include "../IMeshBuffer.h"

/*
struct NewDescriptionArea3D {
	std::array<size_t, 6> points_indexes;
	double_t mu;
	double_t gamma;
	double_t sigma;
	NewDescriptionArea3D(const std::array<size_t, 6>& points_indexes,
		double_t mu, double_t gamma, double_t sigma) {
		this->points_indexes = points_indexes;
		this->mu = mu;
		this->gamma = gamma;
		this->sigma = sigma;
	}
	~NewDescriptionArea3D() {};
};
*/

using field3D = std::pair<std::array<size_t, 6>, std::array<double_t, 3>>;

class CurvedCartesian3DBuffer final : public IMeshBuffer {
private:
	size_t _additional_surfaces_amount_x;
	size_t _additional_surfaces_amount_y;
	size_t _additional_surfaces_amount_z;

	std::vector<std::array<double_t, 3>> _points;
	size_t _areas_amount;
	std::vector<field3D> _areas;

	std::vector<std::pair<size_t, double_t>> _points_x_delimeters;
	std::vector<std::pair<size_t, double_t>> _points_y_delimeters;
	std::vector<std::pair<size_t, double_t>> _points_z_delimeters;

	size_t _borders_amount;
	std::vector<std::array<size_t, 8>> _borders_indexes;

public:
	CurvedCartesian3DBuffer() :
			_additional_surfaces_amount_x(0),
			_additional_surfaces_amount_y(0),
			_additional_surfaces_amount_z(0),
			_points({}), _areas_amount(0), _areas({}),
			_points_x_delimeters({}),
			_points_y_delimeters({}),
			_points_z_delimeters({}),
			_borders_amount(0), _borders_indexes({}) { };

	CurvedCartesian3DBuffer(size_t additional_surfaces_amount_x, size_t additional_surfaces_amount_y, size_t additional_surfaces_amount_z,
							const std::vector<std::array<double_t, 3>>& points,	size_t areas_amount,
							const std::vector<field3D>& areas,
							const std::vector<std::pair<size_t, double_t>>& points_x_delimeters,
							const std::vector<std::pair<size_t, double_t>>& points_y_delimeters,
							const std::vector<std::pair<size_t, double_t>>& points_z_delimeters,
							size_t borders_amount,	const std::vector<std::array<size_t, 8>>& borders_indexes) :
							_additional_surfaces_amount_x(additional_surfaces_amount_x),
							_additional_surfaces_amount_y(additional_surfaces_amount_y),
							_additional_surfaces_amount_z(additional_surfaces_amount_z),
							_points(points), _areas_amount(areas_amount), _areas(areas),
							_points_x_delimeters(points_x_delimeters),
							_points_y_delimeters(points_y_delimeters),
							_points_z_delimeters(points_z_delimeters),
							_borders_amount(borders_amount), _borders_indexes(borders_indexes) {};

	~CurvedCartesian3DBuffer() {};

	inline auto additional_surfaces_amount_x() const noexcept -> size_t { return _additional_surfaces_amount_x; };
	inline auto additional_surfaces_amount_y() const noexcept -> size_t { return _additional_surfaces_amount_y; };
	inline auto additional_surfaces_amount_z() const noexcept -> size_t { return _additional_surfaces_amount_z; };

	inline auto points() const noexcept -> const std::vector<std::array<double_t, 3>>& { return _points; };
	inline auto areas_amount() const noexcept -> size_t { return _areas_amount; }
	inline auto areas() const noexcept -> const std::vector<field3D>& { return _areas; }

	inline auto points_x_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& { return _points_x_delimeters;};
	inline auto points_y_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& { return _points_y_delimeters;};
	inline auto points_z_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& { return _points_z_delimeters;};

	inline auto borders_amount() const noexcept -> size_t {	return _borders_amount; };
	inline auto borders_indexes() const noexcept -> const std::vector<std::array<size_t, 8>>& { return _borders_indexes; }
};