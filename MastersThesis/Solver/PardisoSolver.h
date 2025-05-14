#pragma once

#include "stdafx.h"

#include "ISolver.h"

class PardisoSolver final : public ISolver {
private:
    
	void FromRSFToCSR_Real_1_Sym(int nb, int* ig, int* sz_ia, int* sz_ja); /* {
        *sz_ia = nb + 1;
        *sz_ja = ig[nb] + nb;
    }*/

	void FromRSFToCSR_Real_2_Sym(int nb, int* ig, int* jg, double* di, double* gg,
		MKL_INT* ia, MKL_INT* ja, double* a);

public:
    PardisoSolver() {};
    PardisoSolver(double_t eps, uint32_t max_iter) { this->_eps = eps; this->_max_iter = max_iter; }
    ~PardisoSolver() {};

    GlobalVector solve(GlobalMatrix A, GlobalVector b) override;
};