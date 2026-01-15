#pragma once
#include "../IMesh.h"

class IMeshGenerator;
class CurvedCartesian3DMeshGenerator;

class MESHES_API CartesianHexahedronMesh final : public IMesh {
private:
	std::shared_ptr<IMeshBuffer> _mesh_info;

	// Main data.

	std::vector<std::shared_ptr<IPoint>> _points;
	std::vector<std::vector<size_t>> _elements_indexes;
	std::vector<std::shared_ptr<MeshElements::IMeshElement>> _elements;
	std::vector<std::shared_ptr<IBorder>> _borders;
	std::vector<Edge> _edges;

	// Additional data.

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
	
	auto points() const -> const std::vector<std::shared_ptr<IPoint>> & override { throw std::exception("Not implemented"); }
	auto point(size_t index) const -> std::shared_ptr<IPoint> override { throw std::exception("Not implemented"); }
	auto points_to_write() const -> const std::vector<std::vector<double_t>> override { throw std::exception("Not implemented"); }

	auto elements_indexes() const -> const std::vector<std::vector<size_t>> & override { throw std::exception("Not implemented"); }
	auto element_indexes(size_t index) const -> const std::vector<size_t> & override { throw std::exception("Not implemented"); }
	auto elements() const -> const std::vector<std::shared_ptr<MeshElements::IMeshElement>> & override { throw std::exception("Not implemented"); }
	auto element(size_t index) const -> std::shared_ptr<MeshElements::IMeshElement> override { throw std::exception("Not implemented"); }
	auto elements_to_write() const -> const writable_field override { throw std::exception("Not implemented"); }

	auto borders() const -> const std::vector<std::shared_ptr<IBorder>> & override { throw std::exception("Not implemented"); }
	auto border(size_t index) const -> std::shared_ptr<IBorder> override { throw std::exception("Not implemented"); }
	auto borders_to_write() const -> const std::vector<std::vector<size_t>> override { throw std::exception("Not implemented"); }

	auto edges() const -> const std::vector<Edge> & override { throw std::exception("Not implemented"); }
	auto edge(size_t index) const -> const Edge & override { throw std::exception("Not implemented"); }
	auto edges_to_write() const -> const std::vector<std::vector<size_t>> override { throw std::exception("Not implemented"); }

	auto get_points_indexes(std::shared_ptr<IPoint>) const -> const std::vector<size_t> & override { throw std::exception("Not implemented"); }
	auto get_edges_indexes(std::shared_ptr<IPoint>) const -> const std::vector<size_t> & override { throw std::exception("Not implemented"); }
	auto get_sigma_at(std::shared_ptr<IPoint>) const -> double_t override { throw std::exception("Not implemented"); }

	friend class IMeshGenerator;
	friend class CurvedCartesian3DMeshGenerator;
};