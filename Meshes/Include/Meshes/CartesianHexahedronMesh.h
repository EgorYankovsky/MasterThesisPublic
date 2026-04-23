#pragma once
#include "../Interfaces/ISpaceMesh.h"

class IMeshGenerator;
class CurvedCartesian3DMeshGenerator;

class MESHES_API CartesianHexahedronMesh final : public ISpaceMesh {
private:
	std::shared_ptr<IMeshBuffer> _mesh_info;

	// Anomaly surfaces for splines.
	std::vector<std::shared_ptr<IPoint>> _anomaly_z0_surface_points;
	std::vector<std::shared_ptr<IPoint>> _anomaly_z1_surface_points;
	
	std::vector<std::shared_ptr<IPoint>> _anomaly_y0_surface_points;
	std::vector<std::shared_ptr<IPoint>> _anomaly_y1_surface_points;
	
	std::vector<std::shared_ptr<IPoint>> _anomaly_x0_surface_points;
	std::vector<std::shared_ptr<IPoint>> _anomaly_x1_surface_points;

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
	
	inline auto surfaces_x() const -> MESHES_API const size_t { return _surfaces_x; }
	inline auto surfaces_y() const -> MESHES_API const size_t { return _surfaces_y; }
	inline auto surfaces_z() const -> MESHES_API const size_t { return _surfaces_z; }


	CartesianHexahedronMesh() {}
	~CartesianHexahedronMesh() {}
	
	inline auto points() const -> const std::vector<std::shared_ptr<IPoint>> & override { return _points; }
	inline auto point(size_t index) const -> std::shared_ptr<IPoint> override { 
		if (index >= _points.size()) throw std::exception("Index out of range in CartesianHexahedronMesh::point");
		return _points[index];
	}
	auto points_to_write() const -> const std::vector<std::vector<double>> override;

	auto elements_indexes() const -> const std::vector<std::vector<size_t>> & override { return _elements_indexes; }
	auto element_indexes(size_t index) const -> const std::vector<size_t> & override { 
		if (index >= _elements_indexes.size()) throw std::exception("Index out of range in CartesianHexahedronMesh::element_indexes");
		return _elements_indexes[index];
	}
	auto elements() const -> const std::vector<std::shared_ptr<MeshElements::IMeshElement>> & override { return _elements; }
	auto element(size_t index) const -> std::shared_ptr<MeshElements::IMeshElement> override { 
		if (index >= _elements.size()) throw std::exception("Index out of range in CartesianHexahedronMesh::element");
		return _elements[index];
	}
	auto elements_to_write() const -> const writable_field override;

	auto borders() const -> const std::vector<std::shared_ptr<IBorder>> & override { return _borders; }
	auto border(size_t index) const -> std::shared_ptr<IBorder> override { 
		if (index >= _borders.size()) throw std::exception("Index out of range in CartesianHexahedronMesh::border"); 
		return _borders[index];
	}
	auto borders_to_write() const -> const std::vector<std::vector<size_t>> override;

	auto edges() const -> const std::vector<Edge> & override { return _edges; }
	auto edge(size_t index) const -> const Edge & override { 
		if (index >= _edges.size()) throw std::exception("Index out of range in CartesianHexahedronMesh::edge"); 
		return _edges[index];
	}
	auto edges_to_write() const -> const std::vector<std::vector<size_t>> override;

	auto get_points_indexes(std::shared_ptr<IPoint>) const -> const std::vector<size_t> & override { throw std::exception("Not implemented"); }
	auto get_points_indexes(const double&, const double&, const double&) const -> const std::vector<size_t> & override { throw std::exception("Not implemented."); };
	auto get_edges_indexes(std::shared_ptr<IPoint>) const -> const std::vector<size_t> & override;
	auto get_sigma_at(std::shared_ptr<IPoint>) const -> double override { throw std::exception("Not implemented"); }
	auto get_sigma_at(const double& x, const double& y, const double& z) const -> double override { throw std::exception("Not implemented"); }
	auto get_element_at(std::shared_ptr<IPoint>) const -> std::shared_ptr<MeshElements::IMeshElement>;

	friend class IMeshGenerator;
	friend class CurvedCartesian3DMeshGenerator;
};