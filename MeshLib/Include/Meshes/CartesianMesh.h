#pragma once
#include "IMesh.h"

#include <LoggersHeader.h>	// Bad bad bad

class IMeshGenerator;
template <typename T>
class SimpleCartesian3DMeshGenerator;
template <typename T>
class CurvedCartesian3DMeshGenerator;


template<typename T>
class CartesianMesh final : public IMesh {
private:
	T _type_of_element;
	std::shared_ptr<IMeshBuffer> _mesh_info;
	std::vector<std::shared_ptr<IPoint>> _points;
	std::vector<std::vector<size_t>> _elements_indexes;
	std::vector<T> _elements;

	std::vector<std::shared_ptr<IBorder>> _borders;
	std::vector<Edge> _edges;

	std::vector<double_t> _x;
	std::vector<double_t> _y;
	std::vector<double_t> _z;
	std::vector<double_t> _immutable_x;
	std::vector<double_t> _immutable_y;
	std::vector<double_t> _immutable_z;

	std::vector<std::shared_ptr<IPoint>> _immutable_points;

	std::vector<size_t> _immutable_x_indexes;
	std::vector<size_t> _immutable_y_indexes;
	std::vector<size_t> _immutable_z_indexes;

	std::vector<std::vector<size_t>> _immutable_elements_indexes;
	std::vector<T> _immutable_elements;
	std::vector<std::array<size_t, 8>> _immutable_borders_indexes;


	// For curved mesh.
	size_t _surfaces_x = 0;
	size_t _surfaces_y = 0;
	size_t _surfaces_z = 0;

public:
	CartesianMesh() {}
	~CartesianMesh() {}

	inline auto element_type() const -> std::shared_ptr<IMeshElement> { return std::make_shared<T>(_type_of_element); };

	inline auto points() const -> const std::vector<std::shared_ptr<IPoint>> & override { return _points; }
	inline auto point(size_t index) const -> std::shared_ptr<IPoint> override {
		if (index >= _points.size()) throw std::exception("Index out of range in CylindricalMesh::point");
		return _points[index];
	}
	auto points_to_write() const -> const std::vector<std::vector<double_t>> override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		std::vector<std::vector<double_t>> _formatted_points{};
		try {
			for (const auto& pnt : _points) {
				decltype(auto) converted_point = std::dynamic_pointer_cast<PointXYZ>(pnt);
				_formatted_points.push_back({ converted_point->x, converted_point->y, converted_point->z });
			}
			return _formatted_points;
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in CartesianMesh::points_to_write. Returned empty data.");
			return _formatted_points;
		}
	}


	inline auto elements_indexes() const -> const std::vector<std::vector<size_t>> & override { return _elements_indexes; }
	inline auto element_indexes(size_t index) const -> const std::vector<size_t>& {
		if (index >= _elements_indexes.size()) throw std::exception("Index out of range in CylindricalMesh::element_indexes");
		return _elements_indexes[index];
	}
	auto elements_to_write() const -> const std::vector<std::pair<std::vector<size_t>, std::array<double_t, 3>>> {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		lgr->write_warning_message("CartesianMesh::elements_to_write should be commited.");
		std::vector<std::pair<std::vector<size_t>, std::array<double_t, 3>>> _formatted_elements{};
		try {
			if (_elements_indexes.size() != _elements.size())
				throw std::exception("Raised exception in CartesianMesh::elements_to_write, that shouldn't be raised.");
			
			for (size_t i(0); i < _elements_indexes.size(); ++i) {
				decltype(auto) indexes = _elements_indexes[i];
				std::array<double_t, 3> values = { 1.0, 1.0, 1.0 };
				_formatted_elements.push_back(std::pair<std::vector<size_t>, std::array<double_t, 3>> {indexes, values});
			}
			return _formatted_elements;
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in CartesianMesh::elements_to_write. Returned empty data.");
			return _formatted_elements;
		}
	}

	inline auto elements() const -> const std::vector<T>& { return _elements; }

	inline auto borders() const -> const std::vector<std::shared_ptr<IBorder>> & override { return _borders; }
	inline auto border(size_t index) const -> std::shared_ptr<IBorder> {
		if (index >= _borders.size()) throw std::exception("Index out of range in CylindricalMesh::border");
		return _borders[index];
	}
	auto borders_to_write() const -> const std::vector<std::vector<size_t>> override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		std::vector<std::vector<size_t>> _formatted_borders{};
		try {
			for (const auto& brdr : _borders) {
				decltype(auto) converted_border = std::dynamic_pointer_cast<Border3D>(brdr);
				std::vector<size_t> data{ converted_border->border_type, converted_border->formula_num };
				for (const auto& indx : converted_border->surface_indexes) data.push_back(indx);
				_formatted_borders.push_back(data);
			}
			return _formatted_borders;
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in CartesianMesh::borders_to_write. Returned empty data.");
			return _formatted_borders;
		}
	}

	inline auto edges() const -> const std::vector<Edge> & override { return _edges; }
	inline auto edge(size_t index) const -> const Edge & override {
		if (index >= _edges.size()) throw std::exception("Index out of range in CylindricalMesh::edge");
		return _edges[index];
	}
	auto edges_to_write() const -> const std::vector<std::vector<size_t>> {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		std::vector<std::vector<size_t>> _formatted_edges{};
		try {
			for (const auto& edg : _edges) _formatted_edges.push_back({ edg.p1_index, edg.p2_index });
			return _formatted_edges;
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in CartesianMesh::edges_to_write. Returned empty data.");
			return _formatted_edges;
		}
	}

	inline auto surfaces_x() const noexcept -> size_t { return _surfaces_x;}
	inline auto surfaces_y() const noexcept -> size_t { return _surfaces_y;}
	inline auto surfaces_z() const noexcept -> size_t { return _surfaces_z;}

	friend class IMeshGenerator;
	friend class SimpleCartesian3DMeshGenerator<T>;
	friend class CurvedCartesian3DMeshGenerator<T>;
};