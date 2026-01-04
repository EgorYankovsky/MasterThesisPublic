#pragma once
#include "pch.h"
#include <algorithm>
#include <numeric>
#include "../IMeshGenerator.h"
#include "../MeshElements/Parallelepiped.h"

class MESHES_API SimpleCartesian3DMeshGenerator final : public IMeshGenerator {
private:
	SimpleCartesian3DBuffer _buffer;			// IBuffer?
	std::shared_ptr<CartesianMesh> _mesh;
	
	void generate_points() override;
	void generate_elements() override;
	void generate_edges() override;
	void generate_borders() override;

public:
	SimpleCartesian3DMeshGenerator() {};

	SimpleCartesian3DMeshGenerator(const SimpleCartesian3DBuffer& buffer) : _buffer(buffer) {
		_mesh = std::make_shared<CartesianMesh>();
		_mesh->_mesh_info = std::make_shared<SimpleCartesian3DBuffer>(buffer);
	};

	~SimpleCartesian3DMeshGenerator() {};
	auto generate() -> std::shared_ptr<IMesh> override;
};