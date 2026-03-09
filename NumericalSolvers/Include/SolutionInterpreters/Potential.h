#pragma once

#include <memory>
#include <vector>
#include <MeshHeader.h>

#include "../ISolutionInterpreter.h"
#include "NumericalSolversImport.h"

class NUMERICAL_SOLVERS_API Potential final : public ISolutionInterpreter {
private:
	std::shared_ptr<std::vector<Vector>> _solution;
	std::shared_ptr<ISpaceMesh> _mesh;
	std::shared_ptr<std::vector<double>> _times;
	std::vector<Vector> _A;

	auto get_at_2D(const double& x
				 , const double& y
				 , const double& z
				 , const double& t) const -> vector3D;
	
	auto get_at_2D(const double& x
				 , const double& y
				 , const double& z
				 , const size_t& time_index) const -> vector3D;
	
	auto get_at_3D(const double& x
				 , const double& y
				 , const double& z
				 , const double& t) const -> vector3D;
	
	auto get_at_3D(const double& x
				 , const double& y
				 , const double& z
				 , const size_t& time_index) const -> vector3D;



public:
	Potential() {}
	Potential(std::shared_ptr<std::vector<Vector>> solution
			, std::shared_ptr<ISpaceMesh> mesh
			, std::shared_ptr<std::vector<double>> times) :
			 _solution(solution)
			, _mesh(mesh)
			, _times(times) {
		_A.resize(solution->size());
		std::copy(solution->begin(), solution->end(), _A.begin());
	}

	~Potential() {}
	auto get_at(double x
			  , double y
			  , double z
			  , double t) const -> vector3D override;

	auto get_at(double x
			  , double y
			  , double z
			  , size_t time_index) const -> vector3D override;
};