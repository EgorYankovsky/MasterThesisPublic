#pragma once

#include "stdafx.h"
#include <mkl.h>
#include <omp.h>
#include <iostream>


#include "../ISolver.h"

class PardisoSolver final : public ISolver {
private:
    
    MKL_INT _iparm[64];
    inline void define_default_iparm() { for (int ii = 0; ii < 64; ++ii) _iparm[ii] = 0; };

	void FromRSFToCSR_Real_1_Sym(int nb, int* ig, int* sz_ia, int* sz_ja);

	void FromRSFToCSR_Real_2_Sym(int nb, int* ig, int* jg, double* di, double* gg,
		                         MKL_INT* ia, MKL_INT* ja, double* a);

    void FromRSFToCSR_Real_1_Sym(long long int nb, long long int* ig, long long int* sz_ia, long long int* sz_ja);

    void FromRSFToCSR_Real_2_Sym(long long int nb, long long int* ig, long long int* jg, double* di, double* gg,
                                 long long int* ia, long long int* ja, double* a);

public:
    PardisoSolver() { define_default_iparm(); }
    PardisoSolver(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; define_default_iparm(); }
    PardisoSolver(MKL_INT* iparam) { set_param(iparam); }
    PardisoSolver(MKL_INT* iparam, double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; set_param(iparam); }
    ~PardisoSolver() {};

    GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
    GlobalVector solve_64(GlobalMatrix A, GlobalVector b);
    inline void set_param(MKL_INT* iparam) { for (MKL_INT i = 0; i < 64; ++i) { _iparm[i] = *iparam; iparam++; } };
};