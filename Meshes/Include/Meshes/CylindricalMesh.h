#pragma once
#include "../Interfaces/ISpaceMesh.h"

class IMeshGenerator;
class SimpleCylindrical2DMeshGenerator;

class MESHES_API CylindricalMesh final : public ISpaceMesh {
private:
	// Am I need this?
	std::shared_ptr<SimpleCylindrical2DBuffer> _mesh_info;
	std::vector<double> _immutable_r;		// Am I need this?
	std::vector<double> _immutable_z;		// Am I need this?

	// Main data.

	std::vector<std::shared_ptr<IPoint>> _points;
	std::vector<std::vector<size_t>> _elements_indexes;
	std::vector<std::shared_ptr<MeshElements::IMeshElement>> _elements;
	std::vector<std::shared_ptr<IBorder>> _borders;
	std::vector<Edge> _edges;

	// Additional data.

	std::vector<double> _r;
	std::vector<double> _z;
	std::vector<size_t> _immutable_r_indexes;
	std::vector<size_t> _immutable_z_indexes;
	std::vector<std::vector<size_t>> _immutable_elements_indexes;
	std::vector<std::shared_ptr<MeshElements::IMeshElement>> _immutable_elements;
	std::vector<std::array<size_t, 6>> _immutable_borders_indexes;
public:
	CylindricalMesh() {}
	~CylindricalMesh() {}
	
	inline auto points() const -> const std::vector<std::shared_ptr<IPoint>>& override { return _points; }
	inline auto point(size_t index) const -> std::shared_ptr<IPoint> override {
		if (index >= _points.size()) throw std::exception("Index out of range in CylindricalMesh::point");
		return _points[index];
	}
	auto points_to_write() const -> const std::vector<std::vector<double>> override;

	inline auto elements_indexes() const -> const std::vector<std::vector<size_t>> & override { return _elements_indexes; }
	inline auto element_indexes(size_t index) const -> const std::vector<size_t>& {
		if (index >= _elements_indexes.size()) throw std::exception("Index out of range in CylindricalMesh::element_indexes");
		return _elements_indexes[index];
	}
	inline auto elements() const -> const std::vector<std::shared_ptr<MeshElements::IMeshElement>>& override { return _elements; }
	inline auto element(size_t index) const -> std::shared_ptr<MeshElements::IMeshElement> override {
		if (index >= _elements.size()) throw std::exception("Index out of range in CylindricalMesh::element");
		return _elements[index];
	}
	auto elements_to_write() const -> const writable_field override;
	
	inline auto borders() const -> const std::vector<std::shared_ptr<IBorder>>& override { return _borders; }
	inline auto border(size_t index) const -> std::shared_ptr<IBorder> {
		if (index >= _borders.size()) throw std::exception("Index out of range in CylindricalMesh::border");
		return _borders[index];
	}
	auto borders_to_write() const -> const std::vector<std::vector<size_t>> override;

	inline auto edges() const -> const std::vector<Edge>& override { throw std::exception("CylindricalMesh::edges not implemented."); }
	inline auto edge(size_t index) const -> const Edge & override { throw std::exception("CylindricalMesh::edge not implemented."); }
	auto edges_to_write() const -> const std::vector<std::vector<size_t>> override;

	auto get_points_indexes(std::shared_ptr<IPoint> pnt) const -> const std::vector<size_t> & override;
	auto get_points_indexes(const double&, const double&, const double&) const -> const std::vector<size_t>& override;
	auto get_edges_indexes(std::shared_ptr<IPoint>) const -> const std::vector<size_t> & override { throw std::exception("CylindricalMesh::get_edges_indexes not implemented."); };
	auto get_sigma_at(std::shared_ptr<IPoint> pnt) const -> double override;
	auto get_sigma_at(const double& x, const double& y, const double& z) const -> double override;
	auto get_element_at(std::shared_ptr<IPoint>) const -> std::shared_ptr<MeshElements::IMeshElement>;

	friend class IMeshGenerator;
	friend class SimpleCylindrical2DMeshGenerator;
};