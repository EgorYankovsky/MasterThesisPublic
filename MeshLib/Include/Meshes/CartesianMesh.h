#pragma once
#include "IMesh.h"

class IMeshGenerator;
template <typename T>
class SimpleCartesian3DMeshGenerator;
//template <typename T>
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

	inline auto points() -> const std::vector<std::shared_ptr<IPoint>> & override { return _points; }
	inline auto point(size_t index) -> std::shared_ptr<const IPoint> override {
		if (index >= _points.size()) throw std::exception("Index out of range in CylindricalMesh::point");
		return _points[index];
	}

	inline auto elements_indexes() -> const std::vector<std::vector<size_t>> & override { return _elements_indexes; }
	inline auto element_indexes(size_t index) -> const std::vector<size_t>& {
		if (index >= _elements_indexes.size()) throw std::exception("Index out of range in CylindricalMesh::element_indexes");
		return _elements_indexes[index];
	}

	inline auto elements() -> const std::vector<T>& { return _elements; }

	inline auto borders() -> const std::vector<std::shared_ptr<IBorder>> & override { return _borders; }
	inline auto border(size_t index) -> std::shared_ptr<const IBorder> {
		if (index >= _borders.size()) throw std::exception("Index out of range in CylindricalMesh::border");
		return _borders[index];
	}

	inline auto edges() -> const std::vector<Edge> & override { return _edges; }
	inline auto edge(size_t index) -> const Edge & override {
		if (index >= _edges.size()) throw std::exception("Index out of range in CylindricalMesh::edge");
		return _edges[index];
	}

	inline auto surfaces_x() const noexcept -> size_t { return _surfaces_x;}
	inline auto surfaces_y() const noexcept -> size_t { return _surfaces_y;}
	inline auto surfaces_z() const noexcept -> size_t { return _surfaces_z;}

	friend class IMeshGenerator;
	friend class SimpleCartesian3DMeshGenerator<T>;
	friend class CurvedCartesian3DMeshGenerator;// <T>;
};