#pragma once
#include "../IMeshGenerator.h"
#include "../MeshElements/Rectangle.h"

class MESHES_API SimpleCylindrical2DMeshGenerator final : public IMeshGenerator {
private:
	SimpleCylindrical2DBuffer _buffer;
	std::shared_ptr<CylindricalMesh> _mesh;

	virtual void generate_points() override;
	virtual void generate_elements() override;
	virtual void generate_edges() override;
	virtual void generate_borders() override;

public:
	SimpleCylindrical2DMeshGenerator() {}
	SimpleCylindrical2DMeshGenerator(const SimpleCylindrical2DBuffer& buffer) : _buffer(buffer) {
		_mesh = std::make_shared<CylindricalMesh>();
		_mesh->_mesh_info = std::make_shared<SimpleCylindrical2DBuffer>(buffer);
	};
	~SimpleCylindrical2DMeshGenerator() {};
		
	auto generate() -> std::shared_ptr<IMesh> override;
};