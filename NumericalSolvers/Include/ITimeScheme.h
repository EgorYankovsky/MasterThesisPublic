#pragma once

#include <vector>
#include <memory>

#include <MathematicalObjects.h>
#include <MeshHeader.h>

// [0] - x component
// [1] - y component
// [2] - z component
using vector3D   = std::array<double_t, 3>;

// Scalar function f(r, z, t) => const.
using function2D = std::function<double_t(double_t, double_t, double_t)>;

// Vector-function F(x, y, z, t) => (c1, c2, c3).
using function3D = std::function<vector3D(double_t, double_t, double_t, double_t)>;

class ITimeScheme {
protected:
	virtual void basis_1(SparseMatrix& A
						, const SparseMatrix& M
						, Vector& b
						, const Vector& bi
						, std::shared_ptr<ISpaceMesh> mesh
						, std::vector<double_t>::const_iterator current_time
						, const std::vector<Vector>::const_reverse_iterator& last_sltn) = 0;
	
	virtual void basis_2(SparseMatrix& A
						, const SparseMatrix& M
						, Vector& b
						, const Vector& bi
						, std::shared_ptr<ISpaceMesh> mesh
						, std::vector<double_t>::const_iterator current_time
						, const std::vector<Vector>::const_reverse_iterator& last_sltn) = 0;
	
	virtual void basis_3(SparseMatrix& A
						, const SparseMatrix& M
						, Vector& b
						, const Vector& bi
						, std::shared_ptr<ISpaceMesh> mesh
						, std::vector<double_t>::const_iterator current_time
						, const std::vector<Vector>::const_reverse_iterator& last_sltn) = 0;

public:
	virtual ~ITimeScheme() = default;

	virtual void apply(SparseMatrix& A
					 , const SparseMatrix& M
					 , Vector& b
					 , const Vector& bi
					 , std::shared_ptr<ISpaceMesh> mesh
					 , std::vector<double_t>::const_iterator current_time
					 , const std::vector<Vector>::const_reverse_iterator& last_sltn) = 0;
	
	virtual void apply_initial_conditions(std::vector<Vector>& sltns
										, const function2D& init_cond
										, std::shared_ptr<ISpaceMesh> mesh
										, std::vector<double_t>::iterator& current_time) = 0;
	
	virtual void apply_initial_conditions(std::vector<Vector>& sltns
										, const function2D& init_cond
										, std::shared_ptr<ISpaceMesh> mesh
										, std::vector<double_t>::const_iterator& current_time) = 0;

	virtual void apply_initial_conditions(std::vector<Vector>& sltns
										, const function3D& init_cond
										, std::shared_ptr<ISpaceMesh> mesh
										, std::vector<double_t>::iterator& current_time) = 0;

	virtual void apply_initial_conditions(std::vector<Vector>& sltns
										, const function3D& init_cond
										, std::shared_ptr<ISpaceMesh> mesh
										, std::vector<double_t>::const_iterator& current_time) = 0;
};