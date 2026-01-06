#pragma once

#include <mkl.h>

#include "SolversImport.h"
#include "../ISparseMatrixSolver.h"

class SOLVERS_API PardisoSolver final : public ISparseMatrixSolver {
private:
	MKL_INT _iparm[64];
	inline void define_default_iparm() { for (int ii = 0; ii < 64; ++ii) _iparm[ii] = 0; };

	void FromRSFToCSR_Real_1_Sym(int nb
							   , int* ig
							   , int* sz_ia
							   , int* sz_ja);

	void FromRSFToCSR_Real_2_Sym(int nb
							   , int* ig
							   , int* jg
							   , double* di
							   , double* gg
							   , MKL_INT* ia
							   , MKL_INT* ja
							   , double* a);

	void FromRSFToCSR_Real_1_Sym(long long int nb
							   , long long int* ig
							   , long long int* sz_ia
							   , long long int* sz_ja);

	void FromRSFToCSR_Real_2_Sym(long long int nb
							   , long long int* ig
							   , long long int* jg
							   , double* di
							   , double* gg
							   , long long int* ia
							   , long long int* ja
							   , double* a);

public:
	PardisoSolver() { define_default_iparm(); }

	PardisoSolver(const double_t& eps
				, const uint32_t& max_iter) { 
		this->_eps = eps; 
		this->_max_iter = max_iter; 
		define_default_iparm(); 
	}
	
	PardisoSolver(MKL_INT* iparam) { set_param(iparam); }
	
	PardisoSolver(MKL_INT* iparam
				, const double_t& eps
				, const uint32_t& max_iter) { 
		this->_eps = eps; 
		this->_max_iter = max_iter; 
		set_param(iparam); 
	}
	
	~PardisoSolver() {};

	auto solve(SparseMatrix& A
			 , Vector& b) -> Vector override;

	inline void change_eps(const double_t& eps) noexcept override { }
	inline void change_max_iter(const uint32_t& max_iter) noexcept override { }
	inline void set_param(MKL_INT* iparam) { for (MKL_INT i = 0; i < 64; ++i) { _iparm[i] = *iparam; iparam++; } };
};