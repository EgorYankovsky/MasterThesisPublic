#pragma once

#include <memory>

#include "MeshImport.h"
#include "Include/Meshes/TimeMesh.h"
#include "Include/MeshBuffers/TimeBuffer.h"

class MESHES_API TimeMeshGenerator final {
private:
	TimeBuffer _buffer;
	std::shared_ptr<TimeMesh> _mesh;

	auto generate_nodes_t() -> std::vector<double_t>;
public:
	TimeMeshGenerator() {};
	TimeMeshGenerator(const TimeBuffer& buffer) : _buffer(buffer) {
		_mesh = std::make_shared<TimeMesh>();
	};
	~TimeMeshGenerator() {};

	auto generate() -> std::shared_ptr<TimeMesh>;
};