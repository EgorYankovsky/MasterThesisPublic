#pragma once
#include "IMesh.h"

class IMeshGenerator;
class SimpleCylindrical2DMeshGenerator;

class CylindricalMesh final : public IMesh {
private:
	//T type_of_element;
	Rectangle _type_of_element;
	//std::shared_ptr<IMeshBuffer> _mesh_info;
	std::shared_ptr<SimpleCylindrical2DBuffer> _mesh_info;
	std::vector<std::shared_ptr<IPoint>> _points;
	std::vector<std::vector<size_t>> _elements_indexes;
	std::vector<Rectangle> _elements;
	std::vector<std::shared_ptr<IBorder>> _borders;
	std::vector<Edge> _edges;

	std::vector<double_t> _r;
	std::vector<double_t> _z;
	std::vector<double_t> _immutable_r;
	std::vector<double_t> _immutable_z;
	std::vector<size_t> _immutable_r_indexes;
	std::vector<size_t> _immutable_z_indexes;
	std::vector<std::vector<size_t>> _immutable_elements_indexes;
	std::vector<Rectangle> _immutable_elements;
	std::vector<std::array<size_t, 6>> _immutable_borders_indexes;
public:
	CylindricalMesh() {}
	~CylindricalMesh() {}

	//inline auto element_type() const -> T { return _element_type; };
	inline auto element_type() const -> Rectangle override { return _type_of_element; }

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

	inline auto elements() -> const std::vector<Rectangle>& { return _elements; }

	inline auto borders() -> const std::vector<std::shared_ptr<IBorder>>& override { return _borders; }
	inline auto border(size_t index) -> std::shared_ptr<const IBorder> {
		if (index >= _borders.size()) throw std::exception("Index out of range in CylindricalMesh::border");
		return _borders[index];
	}

	inline auto edges() -> const std::vector<Edge>& override { return _edges; }
	inline auto edge(size_t index) -> const Edge& override {
		if (index >= _edges.size()) throw std::exception("Index out of range in CylindricalMesh::edge");
		return _edges[index];
	}

	friend class IMeshGenerator;// <T>;
	friend class SimpleCylindrical2DMeshGenerator;// <T>;
};