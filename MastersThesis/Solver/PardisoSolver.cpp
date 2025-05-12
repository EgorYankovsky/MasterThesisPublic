#include "PardisoSolver.h"

GlobalVector PardisoSolver::solve(GlobalMatrix A, GlobalVector b) {
    MKL_INT pt[64]{}; for (size_t i(0); i < 64; ++i) pt[i] = 0;
    MKL_INT maxfct = 1;
    MKL_INT mnum = 1;
    MKL_INT mtype = 2; // (2) -> symmetric / (-2) -> non symmetric.
    MKL_INT phase = 13; // (22) -> solve SLAE / (13) -> analysis, factorization and substitution.
    MKL_INT n = A.get_size();
    double* al = A._al.data();
    //double* au = A._au.data();
    double* di = A._di.data();
	
    MKL_INT* ia = (MKL_INT*)A._ig.data();
    MKL_INT* ja = (MKL_INT*)A._jg.data();
    MKL_INT* perm = NULL; perm = new MKL_INT[b.get_size()];
    MKL_INT nrhs = 1;
    MKL_INT iparm[64]{};
    iparm[0] = 1; for (size_t i = 1; i < 64; ++i) iparm[i] = 0;
    MKL_INT msglvl = 1;
    double* pr = &b(0);
    double* x = NULL; x = new double[b.get_size()];
    MKL_INT error = 0;

	PARDISOINIT(pt, &mtype, iparm);

	PARDISO(
		pt,			// 1
		&maxfct,	// 2
		&mnum,		// 3
		&mtype,		// 4
		&phase,		// 5
		&n,			// 6
		al,			// 7
		ia,			// 8
		ja,			// 9
		perm,		// 10
		&nrhs,		// 11
		iparm,		// 12
		&msglvl,	// 13
		pr,			// 14
		x,			// 15
		&error		// 16
	);

	phase = -1; // Close process.
	PARDISO(pt, &maxfct, &mnum, &mtype,
		&phase, &n, al, ia,
		ja, perm, &nrhs, iparm,
		&msglvl, pr, x, &error);

	std::cout << "info=" << error << std::endl;

	if (al) { delete[] al;  al = NULL; }
	if (x) { delete[] x;  x = NULL; }
	if (pr) { delete[] pr; pr = NULL; }
	if (ia) { delete[] ia; ia = NULL; }
	if (ja) { delete[] ja; ja = NULL; }
	if (perm) { delete[] perm; perm = NULL; }

	GlobalVector ans(x);

    return ans;
}
