#pragma once

#include <memory>
#include <vector>
#include <MeshHeader.h>

#include "../ISolutionInterpreter.h"
#include "TasksImport.h"

class TASKS_API Potential final : public ISolutionInterpreter {
private:
	std::shared_ptr<ISpaceMesh> _mesh;
	std::shared_ptr<TimeMesh> _time_mesh;
	std::vector<Vector> _A;

	auto get_at_2D(const double& x
				 , const double& y
				 , const double& z
				 , const double& t) const -> vector3D;
	
	auto get_at_3D(const double& x
				 , const double& y
				 , const double& z
				 , const double& t) const -> vector3D;
	
	Potential(const std::vector<Vector>& A
			, std::shared_ptr<ISpaceMesh> mesh
			, std::shared_ptr<TimeMesh> time_mesh) :
		_A(A), _mesh(mesh), _time_mesh(time_mesh) { }

public:

	~Potential() {}

	static auto create(std::shared_ptr<std::vector<Vector>> solution
					 , std::shared_ptr<ISpaceMesh> mesh
					 , std::shared_ptr<TimeMesh> time_mesh) -> Potential {
		assert(("Times and solution have different size.", time_mesh->times().size() == solution->size()));
		std::vector<Vector> A(solution->begin(), solution->end());
		return Potential(A, mesh, time_mesh);
	}

	auto get_at(const double& x
			  , const double& y
			  , const double& z
			  , const double& t) const -> vector3D override;

	auto get_at(const double& x
		, const double& y
		, const double& z
		, const double& radius
		, const double& t) const -> vector3D override {
		throw std::exception("Potential counts without radius.");
	}
};