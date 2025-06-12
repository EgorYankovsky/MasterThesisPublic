#pragma once

#include "..\Mathematical objects\GlobalMatrix.h"
#include "..\Mathematical objects\GlobalVector.h"
#include "..\Mesh\Meshes\GeneralMeshesHeader.h"
#include "..\Functions\Functions.h"

class ITimeScheme {
protected:
	
	int16_t _time_basis = -1;
	virtual void apply_initial_conditions(std::vector<GlobalVector>* solutions, CartesianMesh* mesh, double_t current_time) = 0;

public:
	virtual void apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b, 
					   CylindricalMesh* mesh, TimeMesh* time_mesh, 
					   std::vector<GlobalVector>* solutions, size_t& time_iter) = 0;
	virtual void apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
					   CartesianMesh* mesh, TimeMesh* time_mesh,
					   std::vector<GlobalVector>* solutions, size_t& time_iter) = 0;

	virtual ~ITimeScheme() = default;
};