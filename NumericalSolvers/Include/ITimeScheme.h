#pragma once
#include "pch.h"

class ITimeScheme {
protected:
	virtual void basis_1(SparseMatrix& A
						, const SparseMatrix& M
						, Vector& b
						, const Vector& bi
						, std::shared_ptr<IMesh> mesh
						, std::vector<double_t>::const_iterator current_time
						, const std::vector<Vector>::const_reverse_iterator& last_sltn) = 0;
	
	virtual void basis_2(SparseMatrix& A
						, const SparseMatrix& M
						, Vector& b
						, const Vector& bi
						, std::shared_ptr<IMesh> mesh
						, std::vector<double_t>::const_iterator current_time
						, const std::vector<Vector>::const_reverse_iterator& last_sltn) = 0;
	
	virtual void basis_3(SparseMatrix& A
						, const SparseMatrix& M
						, Vector& b
						, const Vector& bi
						, std::shared_ptr<IMesh> mesh
						, std::vector<double_t>::const_iterator current_time
						, const std::vector<Vector>::const_reverse_iterator& last_sltn) = 0;
public:
	virtual ~ITimeScheme() = default;
	virtual void apply(SparseMatrix& A
					 , const SparseMatrix& M
					 , Vector& b
					 , const Vector& bi
					 , std::shared_ptr<IMesh> mesh
					 , std::vector<double_t>::const_iterator current_time
					 , const std::vector<Vector>::const_reverse_iterator& last_sltn) = 0;
	virtual void apply_initial_conditions(std::vector<Vector>& sltns
										, const function2D& init_cond
										, std::shared_ptr<IMesh> mesh
										, std::vector<double_t>::iterator& current_time) = 0;

	virtual void apply_initial_conditions(std::vector<Vector>& sltns
										, const function3D& init_cond
										, std::shared_ptr<IMesh> mesh
										, std::vector<double_t>::iterator& current_time) = 0;
};