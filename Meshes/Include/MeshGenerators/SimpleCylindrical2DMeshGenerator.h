#pragma once
#include "../Interfaces/IMeshGenerator.h"
#include "../MeshElements/Rectangle.h"

class MESHES_API SimpleCylindrical2DMeshGenerator final : public IMeshGenerator {
private:
	SimpleCylindrical2DBuffer _buffer;
	std::shared_ptr<CylindricalMesh> _mesh;

	void generate_points() override;
	void generate_elements() override;
	void generate_edges() override;
	void generate_borders() override;

public:
	SimpleCylindrical2DMeshGenerator() {}
	SimpleCylindrical2DMeshGenerator(const SimpleCylindrical2DBuffer& buffer) : _buffer(buffer) {
		_mesh = std::make_shared<CylindricalMesh>();
		_mesh->_mesh_info = std::make_shared<SimpleCylindrical2DBuffer>(buffer);
	};
	~SimpleCylindrical2DMeshGenerator() {};
		
	auto generate() -> std::shared_ptr<ISpaceMesh> override;
};