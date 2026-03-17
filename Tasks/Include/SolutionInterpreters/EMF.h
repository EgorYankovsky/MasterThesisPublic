#pragma once

#include <memory>
#include <vector>
#include <MeshHeader.h>

#include "../ISolutionInterpreter.h"
#include "TasksImport.h"

class TASKS_API EMF final : public ISolutionInterpreter {
private:
	std::shared_ptr<std::vector<Vector>> _solution;
	std::shared_ptr<ISpaceMesh> _mesh;
	std::shared_ptr<TimeMesh> _time_mesh;
	std::vector<Vector> _EMF;

	auto get_at_2D(const double& x
				 , const double& y
				 , const double& z
				 , const double& radius
				 , const double& t) const -> vector3D;

	auto get_at_3D(const double& x
				 , const double& y
				 , const double& z
				 , const double& radius
				 , const double& t) const -> vector3D;

	EMF(std::shared_ptr<std::vector<Vector>> solution
	  , std::shared_ptr<ISpaceMesh> mesh
	  , std::shared_ptr<TimeMesh> time_mesh) :
	  _solution(solution)
	  , _mesh(mesh)
	  , _time_mesh(time_mesh) {
	}


public:
	
	static auto create(std::shared_ptr<std::vector<Vector>> solution
		, std::shared_ptr<ISpaceMesh> mesh
		, std::shared_ptr<TimeMesh> time_mesh) -> EMF {
		assert(("Times and solution have different size.", time_mesh->times().size() == solution->size()));
		return EMF(solution, mesh, time_mesh);
	}


	~EMF() {}
	auto get_at(const double& x
			  , const double& y
			  , const double& z
			  , const double& t) const -> vector3D override {
		throw std::exception("EMF field counts with radius.");
	}

	auto get_at(const double& x
			  , const double& y
			  , const double& z
			  , const double& radius
			  , const double& t) const -> vector3D override;
};