#pragma once
#include "../Interfaces/ISpaceMesh.h"

class IMeshGenerator;
class SimpleCartesian3DMeshGenerator;

class MESHES_API CartesianMesh final : public ISpaceMesh {
private:
	std::shared_ptr<IMeshBuffer> _mesh_info;
	
	// Main data.
	
	std::vector<std::shared_ptr<IPoint>> _points;
	std::vector<std::vector<size_t>> _elements_indexes;
	std::vector<std::shared_ptr<MeshElements::IMeshElement>> _elements;
	std::vector<std::shared_ptr<IBorder>> _borders;
	std::vector<Edge> _edges;

	// Additional data.

	std::vector<double> _x;
	std::vector<double> _y;
	std::vector<double> _z;
	std::vector<double> _immutable_x;
	std::vector<double> _immutable_y;
	std::vector<double> _immutable_z;

	std::vector<std::shared_ptr<IPoint>> _immutable_points;

	std::vector<size_t> _immutable_x_indexes;
	std::vector<size_t> _immutable_y_indexes;
	std::vector<size_t> _immutable_z_indexes;

	std::vector<std::vector<size_t>> _immutable_elements_indexes;
	std::vector<std::shared_ptr<MeshElements::IMeshElement>> _immutable_elements;
	std::vector<std::array<size_t, 8>> _immutable_borders_indexes;


	// For curved mesh.
	size_t _surfaces_x = 0;
	size_t _surfaces_y = 0;
	size_t _surfaces_z = 0;

public:
	CartesianMesh() {}
	~CartesianMesh() {}

	inline auto points() const -> const std::vector<std::shared_ptr<IPoint>> & override { return _points; }
	inline auto point(size_t index) const -> std::shared_ptr<IPoint> override {
		if (index >= _points.size()) throw std::exception("Index out of range in CartesianMesh::point");
		return _points[index];
	}
	auto points_to_write() const -> const std::vector<std::vector<double>> override;


	inline auto elements_indexes() const -> const std::vector<std::vector<size_t>> & override { return _elements_indexes; }
	inline auto element_indexes(size_t index) const -> const std::vector<size_t>& {
		if (index >= _elements_indexes.size()) throw std::exception("Index out of range in CartesianMesh::element_indexes");
		return _elements_indexes[index];
	}
	inline auto elements() const -> const std::vector<std::shared_ptr<MeshElements::IMeshElement>>& { return _elements; }
	inline auto element(size_t index) const -> std::shared_ptr<MeshElements::IMeshElement> {
		if (index >= _elements.size()) throw std::exception("Index out of range in CartesianMesh::point");
		return _elements[index];
	}
	auto elements_to_write() const -> const writable_field override;

	
	inline auto borders() const -> const std::vector<std::shared_ptr<IBorder>> & override { return _borders; }
	inline auto border(size_t index) const -> std::shared_ptr<IBorder> {
		if (index >= _borders.size()) throw std::exception("Index out of range in CartesianMesh::border");
		return _borders[index];
	}
	auto borders_to_write() const -> const std::vector<std::vector<size_t>> override;

	
	inline auto edges() const -> const std::vector<Edge> & override { return _edges; }
	inline auto edge(size_t index) const -> const Edge & override {
		if (index >= _edges.size()) throw std::exception("Index out of range in CartesianMesh::edge");
		return _edges[index];
	}
	auto edges_to_write() const -> const std::vector<std::vector<size_t>> override;

	
	//inline auto surfaces_x() const noexcept -> MESHES_API size_t { return _surfaces_x; }
	//inline auto surfaces_y() const noexcept -> MESHES_API size_t { return _surfaces_y; }
	//inline auto surfaces_z() const noexcept -> MESHES_API size_t { return _surfaces_z;}

	
	auto get_points_indexes(std::shared_ptr<IPoint> pnt) const -> const std::vector<size_t> & override;
	auto get_points_indexes(const double&, const double&, const double&) const -> const std::vector<size_t> & override { throw std::exception("Not implemented."); };
	auto get_edges_indexes(std::shared_ptr<IPoint>) const -> const std::vector<size_t> & override;
	auto get_sigma_at(std::shared_ptr<IPoint> pnt) const -> double override;
	auto get_sigma_at(const double& x, const double& y, const double& z) const -> double override { throw std::exception("Not implemented."); }
	auto get_element_at(std::shared_ptr<IPoint>) const -> std::shared_ptr<MeshElements::IMeshElement>;

	friend class IMeshGenerator;
	friend class SimpleCartesian3DMeshGenerator;
};