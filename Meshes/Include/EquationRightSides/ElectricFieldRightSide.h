#pragma once
#include <vector>
#include <memory>

#include <MathematicalObjects.h>
#include <MeshHeader.h>

#include "MeshImport.h"

#include "Include/Interfaces/IEquationRightSide.h"

// Simple 2D version.
class MESHES_API ElectricFieldRightSide : public IEquationRightSide {
private:
	std::shared_ptr<std::vector<Vector>> _solution;
	std::shared_ptr<ISpaceMesh> _mesh;
	std::shared_ptr<TimeMesh> _time_mesh;
public:
	ElectricFieldRightSide(std::shared_ptr<std::vector<Vector>> sln,
						   std::shared_ptr<ISpaceMesh> mesh,
						   std::shared_ptr<TimeMesh> time_mesh) : _solution(sln), _mesh(mesh), _time_mesh(time_mesh) {}
	
	static auto create(std::shared_ptr<std::vector<Vector>> sln,
					   std::shared_ptr<ISpaceMesh> mesh,
					   std::shared_ptr<TimeMesh> time_mesh) -> ElectricFieldRightSide {
		return ElectricFieldRightSide(sln, mesh, time_mesh);
	}

	~ElectricFieldRightSide() {}

	auto count(const double& x
			 , const double& y
			 , const double& z
			 , const double& t) const noexcept -> std::array<double, 3> override;
};