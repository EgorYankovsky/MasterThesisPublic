#pragma once
#include "../Interfaces/IMeshGenerator.h"
#include "../JacobiConverter/Jacobi.h"
#include "../Splines/CurveSpline.h"
#include "../Splines/LineSpline.h"
#include "../MeshElements/Hexahedron.h"

using area3D    = std::vector<std::vector<std::vector<std::shared_ptr<IPoint>>>>;
using surface2D = std::vector<std::vector<std::shared_ptr<IPoint>>>;
using line1D    = std::vector<std::shared_ptr<IPoint>>;

class MESHES_API CurvedCartesian3DMeshGenerator final : public IMeshGenerator {
private:
	CurvedCartesian3DBuffer _buffer;
	std::shared_ptr<CartesianHexahedronMesh> _mesh;
	
    void generate_points() override;
    void generate_elements() override;
    void generate_edges() override;
	void generate_borders() override;

public:
	CurvedCartesian3DMeshGenerator() {};

	CurvedCartesian3DMeshGenerator(const CurvedCartesian3DBuffer& buffer) : _buffer(buffer) {
		//_mesh = std::make_shared<CartesianMesh<Hexahedron>>();
		_mesh = std::make_shared<CartesianHexahedronMesh>();
		//_mesh->_mesh_info = std::make_shared<CurvedCartesian3DBuffer>(buffer);
	};
	
	~CurvedCartesian3DMeshGenerator() {};

	auto generate() -> std::shared_ptr<ISpaceMesh> override;
};