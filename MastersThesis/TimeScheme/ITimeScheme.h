#pragma once

#include "..\Mathematical objects\GlobalMatrix.h"
#include "..\Mathematical objects\GlobalVector.h"
#include "..\Mesh\Meshes\GeneralMeshesHeader.h"

class ITimeScheme {
protected:
	int16_t _time_basis = -1;
public:
	virtual void apply(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
					   CylindricalMesh* mesh, TimeMesh* time_mesh, 
					   std::vector<GlobalVector>* solutions, size_t& time_iter) = 0;
	virtual ~ITimeScheme() = default;
};