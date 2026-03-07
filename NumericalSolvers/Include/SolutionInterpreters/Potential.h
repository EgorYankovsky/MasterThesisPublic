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
	std::shared_ptr<std::vector<double_t>> _times;
	std::vector<Vector> _A;

	auto get_at_2D(const double_t& x
				 , const double_t& y
				 , const double_t& z
				 , const double_t& t) const -> vector3D;
	
	auto get_at_2D(const double_t& x
				 , const double_t& y
				 , const double_t& z
				 , const size_t& time_index) const -> vector3D;
	
	auto get_at_3D(const double_t& x
				 , const double_t& y
				 , const double_t& z
				 , const double_t& t) const -> vector3D;
	
	auto get_at_3D(const double_t& x
				 , const double_t& y
				 , const double_t& z
				 , const size_t& time_index) const -> vector3D;



public:
	Potential() {}
	Potential(std::shared_ptr<std::vector<Vector>> solution
			, std::shared_ptr<ISpaceMesh> mesh
			, std::shared_ptr<std::vector<double_t>> times) :
			 _solution(solution)
			, _mesh(mesh)
			, _times(times) {
		_A.resize(solution->size());
		std::copy(solution->begin(), solution->end(), _A.begin());
	}

	~Potential() {}
	auto get_at(double_t x
			  , double_t y
			  , double_t z
			  , double_t t) const -> vector3D override;

	auto get_at(double_t x
			  , double_t y
			  , double_t z
			  , size_t time_index) const -> vector3D override;
};