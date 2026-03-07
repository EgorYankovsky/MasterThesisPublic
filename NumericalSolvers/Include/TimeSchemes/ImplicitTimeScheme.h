#pragma once

#include "..\ITimeScheme.h"
#include "NumericalSolversImport.h"

class NUMERICAL_SOLVERS_API ImplicitTimeScheme final : public ITimeScheme {
private:
	size_t _basis_num = 0;

	void basis_1(SparseMatrix& A
				, const SparseMatrix& M
				, Vector& b
				, const Vector& bi
				, std::shared_ptr<ISpaceMesh> mesh
		, std::vector<double_t>::const_iterator current_time
		, const std::vector<Vector>::const_reverse_iterator& last_sltn) override;

	void basis_2(SparseMatrix& A
				, const SparseMatrix& M
				, Vector& b
				, const Vector& bi
				, std::shared_ptr<ISpaceMesh> mesh
				, std::vector<double_t>::const_iterator current_time
				, const std::vector<Vector>::const_reverse_iterator& last_sltn) override;

	void basis_3(SparseMatrix& A
				, const SparseMatrix& M
				, Vector& b
				, const Vector& bi
				, std::shared_ptr<ISpaceMesh> mesh
				, std::vector<double_t>::const_iterator current_time
				, const std::vector<Vector>::const_reverse_iterator& last_sltn) override;

	ImplicitTimeScheme(size_t basis_num) : _basis_num(basis_num) {}
public:
	static auto create(size_t basis_num) -> NUMERICAL_SOLVERS_API ImplicitTimeScheme {
		return ImplicitTimeScheme(basis_num);
	}
	~ImplicitTimeScheme() {}

	void apply(SparseMatrix& A
			 , const SparseMatrix& M
			 , Vector& b
			 , const Vector& bi
			 , std::shared_ptr<ISpaceMesh> mesh
			 , std::vector<double_t>::const_iterator current_time
			 , const std::vector<Vector>::const_reverse_iterator& last_sltn) override;

	void apply_initial_conditions(std::vector<Vector>& sltns
								, const function2D& init_cond
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double_t>::iterator&) override;
	
	void apply_initial_conditions(std::vector<Vector>& sltns
								, const function2D& init_cond
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double_t>::const_iterator&) override;
	
	void apply_initial_conditions(std::vector<Vector>& sltns
								, const function3D& init_cond
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double_t>::iterator&) override;

	void apply_initial_conditions(std::vector<Vector>& sltns
								, const function3D& init_cond
								, std::shared_ptr<ISpaceMesh> mesh
								, std::vector<double_t>::const_iterator&) override;
};