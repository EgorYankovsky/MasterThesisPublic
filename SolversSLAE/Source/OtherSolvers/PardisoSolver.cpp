#include "pch.h"
#include "Include/OtherSolvers/PardisoSolver.h"

#pragma region PARDISOConvertation
void
PardisoSolver::FromRSFToCSR_Real_1_Sym(int nb
									 , int* ig
									 , int* sz_ia
									 , int* sz_ja) {
	*sz_ia = nb + 1;
	*sz_ja = ig[nb] + nb;
}

void
PardisoSolver::FromRSFToCSR_Real_2_Sym(int nb
									 , int* ig
									 , int* jg
									 , double* di
									 , double* gg
									 , MKL_INT* ia
									 , MKL_INT* ja
									 , double* a) {
	int i, j, k;
	std::vector<MKL_INT> adr;
	adr.resize(nb, 0);
	for (i = 0; i < nb; i++) {
		adr[i] += 1;
		for (j = ig[i]; j <= ig[i + 1] - 1; j++) {
			k = jg[j];
			adr[k]++;
		}
	}
	// ia
	ia[0] = 0;
	for (i = 0; i < nb; i++) ia[i + 1] = ia[i] + adr[i];

	// ja,  a
	for (i = 0; i < ig[nb] + nb; i++) a[i] = 0;
	for (i = 0; i < nb; i++) adr[i] = ia[i];

	for (i = 0; i < nb; i++) {
		ja[adr[i]] = i;
		a[adr[i]] = di[i];
		adr[i]++;
	}

	for (i = 0; i < nb; i++) {
		for (j = ig[i]; j <= ig[i + 1] - 1; j++) {
			k = jg[j];
			ja[adr[k]] = i;
			a[adr[k]] = gg[j];
			adr[k]++;
		}
	}
}

void
PardisoSolver::FromRSFToCSR_Real_1_Sym(long long int nb
									 , long long int* ig
									 , long long int* sz_ia
									 , long long int* sz_ja) {
	*sz_ia = nb + 1;
	*sz_ja = ig[nb] + nb;
}

void
PardisoSolver::FromRSFToCSR_Real_2_Sym(long long int nb
									 , long long int* ig
									 , long long int* jg
									 , double* di
									 , double* gg
									 , long long int* ia
									 , long long int* ja
									 , double* a) {
	int i, j, k;
	std::vector<long long int> adr;
	adr.resize(nb, 0);
	for (i = 0; i < nb; i++) {
		adr[i] += 1;
		for (j = ig[i]; j <= ig[i + 1] - 1; j++) {
			k = jg[j];
			adr[k]++;
		}
	}
	// ia
	ia[0] = 0;
	for (i = 0; i < nb; i++) ia[i + 1] = ia[i] + adr[i];

	// ja,  a
	for (i = 0; i < ig[nb] + nb; i++) a[i] = 0;
	for (i = 0; i < nb; i++) adr[i] = ia[i];

	for (i = 0; i < nb; i++) {
		ja[adr[i]] = i;
		a[adr[i]] = di[i];
		adr[i]++;
	}

	for (i = 0; i < nb; i++) {
		for (j = ig[i]; j <= ig[i + 1] - 1; j++) {
			k = jg[j];
			ja[adr[k]] = i;
			a[adr[k]] = gg[j];
			adr[k]++;
		}
	}
}
#pragma endregion

#pragma region PARDISOSolvers
auto
PardisoSolver::solve(SparseMatrix& A
				   , Vector& b) -> Vector {
	//decltype(auto) clog = std::make_shared<ConsoleLogger>();
	int i;
	auto max_threads = omp_get_max_threads();
	mkl_set_num_threads(max_threads);
	mkl_set_dynamic(false);

	int ig_n_1 = 0;
	int sz_ia = 0;
	int sz_ja = 0;

	int nb;
	int* ig = NULL;
	int* jg = NULL;
	double* di = NULL;
	double* ggl = NULL;

	MKL_INT pt[64]; for (int i(0); i < 64; ++i) pt[i] = 0;
	MKL_INT maxfct = 1;
	MKL_INT	mnum = 1;
	
	MKL_INT mtype = -2;
	//MKL_INT mtype = 2;
	
	MKL_INT phase = 13;
	MKL_INT n = 0;
	double* a = NULL;
	MKL_INT* ia = NULL;
	MKL_INT* ja = NULL;
	MKL_INT* perm = NULL;
	MKL_INT nrhs = 1;

	MKL_INT msglvl = 1;
#ifdef _DEBUG
	msglvl = 1;
#endif

	double* pr = NULL;
	double* x = NULL;
	MKL_INT error = 0;

	//throw std::exception("Not implemented Pardiso Solver");
	nb = static_cast<int>(b.get_size());
	ig = new int[nb + 1];
	for (size_t ii(0); ii < nb + 1; ++ii) ig[ii] = static_cast<int>(A.ig(ii));
	ig_n_1 = ig[nb];
	jg = new int[ig_n_1];
	for (size_t ii(0); ii < ig_n_1; ++ii) jg[ii] = static_cast<int>(A.jg(ii));
	di = new double[nb];
	for (size_t ii(0); ii < nb; ++ii) di[ii] = static_cast<double>(A.di(ii));
	ggl = new double[ig_n_1];
	for (size_t ii(0); ii < ig_n_1; ++ii) ggl[ii] = static_cast<double>(A.al(ii));
	pr = new double[nb];
	for (size_t ii(0); ii < nb; ++ii) pr[ii] = static_cast<double>(b(ii));

	FromRSFToCSR_Real_1_Sym(nb, ig, &sz_ia, &sz_ja);

	ia = new MKL_INT[sz_ia];
	ja = new MKL_INT[sz_ja];
	a = new double[sz_ja];

	FromRSFToCSR_Real_2_Sym(nb, ig, jg, di, ggl, ia, ja, a);

	for (i = 0; i < sz_ia; i++) ia[i]++;
	for (i = 0; i < sz_ja; i++) ja[i]++;

	if (ig) { delete[] ig; ig = NULL; }
	if (jg) { delete[] jg; jg = NULL; }
	if (di) { delete[] di; di = NULL; }
	if (ggl) { delete[] ggl; ggl = NULL; }


	//// PARDISO
	n = nb;
	x = new double[nb];
	perm = new MKL_INT[nb];

	PARDISO(
		pt,			// 1
		&maxfct,	// 2
		&mnum,		// 3
		&mtype,		// 4
		&phase,		// 5
		&n,			// 6
		a,			// 7
		ia,			// 8
		ja,			// 9
		perm,		// 10
		&nrhs,		// 11
		_iparm,		// 12
		&msglvl,	// 13
		pr,			// 14
		x,			// 15
		&error);	// 16


	if (error != 0) {
		std::cout << "Pardiso error" << std::endl;
		try {
			std::cout << (*_error_messages.find(error)).second << std::endl;
		}
		catch (const std::exception&) {
			std::cout << "Unexpected error parameter: " << error << std::endl;
 		}
		return Vector();
	}
	//else clog->write_pass_message("PARDISO error status: " + error);
	Vector ans(x, nb);

	phase = -1;

	PARDISO(pt, &maxfct, &mnum, &mtype, &phase,
		&n,	a, ia, ja, perm, &nrhs, _iparm,	&msglvl,
		pr,	x, &error);

	if (a) { delete[] a;  a = NULL; }
	if (x) { delete[] x;  x = NULL; }
	if (pr) { delete[] pr; pr = NULL; }
	if (ia) { delete[] ia; ia = NULL; }
	if (ja) { delete[] ja; ja = NULL; }
	if (perm) { delete[] perm; perm = NULL; }
	return ans;
}

void 
PardisoSolver::decompose(const SparseMatrix& A
					   , int* L
					   , int* U) {
	int i;
	auto max_threads = omp_get_max_threads();
	mkl_set_num_threads(max_threads);
	mkl_set_dynamic(false);

	int ig_n_1 = 0;
	int sz_ia = 0;
	int sz_ja = 0;

	int nb;
	int* ig = NULL;
	int* jg = NULL;
	double* di = NULL;
	double* ggl = NULL;

	MKL_INT pt[64]; for (int i(0); i < 64; ++i) pt[i] = 0;
	MKL_INT maxfct = 1;
	MKL_INT	mnum = 1;

	MKL_INT mtype = -2;
	//MKL_INT mtype = 2;

	// MKL_INT phase = 13;
	MKL_INT phase = 12;
	MKL_INT n = 0;
	double* a = NULL;
	MKL_INT* ia = NULL;
	MKL_INT* ja = NULL;
	MKL_INT* perm = NULL;
	MKL_INT nrhs = 1;

	MKL_INT msglvl = 1;
#ifdef _DEBUG
	msglvl = 1;
#endif

	double* pr = NULL;
	double* x = NULL;
	MKL_INT error = 0;

	//throw std::exception("Not implemented Pardiso Solver");
	//nb = static_cast<int>(b.get_size());
	nb = 0;
	ig = new int[nb + 1];
	for (size_t ii(0); ii < nb + 1; ++ii) ig[ii] = static_cast<int>(A.ig(ii));
	ig_n_1 = ig[nb];
	jg = new int[ig_n_1];
	for (size_t ii(0); ii < ig_n_1; ++ii) jg[ii] = static_cast<int>(A.jg(ii));
	di = new double[nb];
	for (size_t ii(0); ii < nb; ++ii) di[ii] = static_cast<double>(A.di(ii));
	ggl = new double[ig_n_1];
	for (size_t ii(0); ii < ig_n_1; ++ii) ggl[ii] = static_cast<double>(A.al(ii));
	pr = new double[nb];
	//for (size_t ii(0); ii < nb; ++ii) pr[ii] = static_cast<double>(b(ii));

	FromRSFToCSR_Real_1_Sym(nb, ig, &sz_ia, &sz_ja);

	ia = new MKL_INT[sz_ia];
	ja = new MKL_INT[sz_ja];
	a = new double[sz_ja];

	FromRSFToCSR_Real_2_Sym(nb, ig, jg, di, ggl, ia, ja, a);

	for (i = 0; i < sz_ia; i++) ia[i]++;
	for (i = 0; i < sz_ja; i++) ja[i]++;

	if (ig) { delete[] ig; ig = NULL; }
	if (jg) { delete[] jg; jg = NULL; }
	if (di) { delete[] di; di = NULL; }
	if (ggl) { delete[] ggl; ggl = NULL; }


	//// PARDISO
	n = nb;
	x = new double[nb];
	perm = new MKL_INT[nb];

	PARDISO(
		pt,			// 1
		&maxfct,	// 2
		&mnum,		// 3
		&mtype,		// 4
		&phase,		// 5
		&n,			// 6
		a,			// 7
		ia,			// 8
		ja,			// 9
		perm,		// 10
		&nrhs,		// 11
		_iparm,		// 12
		&msglvl,	// 13
		pr,			// 14
		x,			// 15
		&error);	// 16


	if (error != 0) {
		std::cout << "Pardiso error" << std::endl;
		try {
			std::cout << (*_error_messages.find(error)).second << std::endl;
		}
		catch (const std::exception&) {
			std::cout << "Unexpected error parameter: " << error << std::endl;
		}
	}
	//else clog->write_pass_message("PARDISO error status: " + error);
	Vector ans(x, nb);

	phase = -1;

	PARDISO(pt, &maxfct, &mnum, &mtype, &phase,
		&n, a, ia, ja, perm, &nrhs, _iparm, &msglvl,
		pr, x, &error);

	if (a) { delete[] a;  a = NULL; }
	if (x) { delete[] x;  x = NULL; }
	if (pr) { delete[] pr; pr = NULL; }
	if (ia) { delete[] ia; ia = NULL; }
	if (ja) { delete[] ja; ja = NULL; }
	if (perm) { delete[] perm; perm = NULL; }
}

/*
auto
PardisoSolver::solve_64(SparseMatrix A, Vector b) -> Vector {
	long long int iparm64[64]{};
	for (long long int i = 0; i < 64; ++i) iparm64[i] = static_cast<long long int>(_iparm[i]);
	int i;
	mkl_set_num_threads(16);
	mkl_set_dynamic(false);

	long long int ig_n_1 = 0;
	long long int sz_ia = 0;
	long long int sz_ja = 0;

	long long int nb;
	long long int* ig = NULL;
	long long int* jg = NULL;
	double* di = NULL;
	double* ggl = NULL;

	long long int pt[64]; for (int i(0); i < 64; ++i) pt[i] = 0;
	long long int maxfct = 1;
	long long int mnum = 1;
	long long int mtype = 2;
	long long int phase = 13;
	long long int n = 0;
	double* a = NULL;
	long long int* ia = NULL;
	long long int* ja = NULL;
	long long int* perm = NULL;
	long long int nrhs = 1;
	//MKL_INT iparm[64];
	std::fill_n(_iparm, 64, 0);

	_iparm[0] = 1;
	_iparm[1] = 3;   // METIS
	_iparm[2] = 3;   // Parallel analysis
	//iparm[4] = 1;   // Adaptive memory allocation
	//iparm[23] = 10; // Hybrid factorization
	_iparm[24] = 1;  // Parallel solution
	_iparm[28] = 1;  // 64-bit indexes

	long long int msglvl = 0;
#ifdef _DEBUG
	msglvl = 1;
#endif
	double* pr = NULL;
	double* x = NULL;
	long long int error = 0;

	throw std::exception("Not implemented Pardiso Solver");
	nb = static_cast<long long int>(b.get_size());
	ig = new long long int[nb + 1];
	for (size_t ii(0); ii < nb + 1; ++ii) ig[ii] = static_cast<long long int>(A.ig(ii));
	ig_n_1 = ig[nb];
	jg = new long long int[ig_n_1];
	for (size_t ii(0); ii < ig_n_1; ++ii) jg[ii] = static_cast<long long int>(A.jg(ii));
	di = new double[nb];
	for (size_t ii(0); ii < nb; ++ii) di[ii] = static_cast<double>(A.di(ii));
	ggl = new double[ig_n_1];
	for (size_t ii(0); ii < ig_n_1; ++ii) ggl[ii] = static_cast<double>(A.al(ii));
	pr = new double[nb];
	for (size_t ii(0); ii < nb; ++ii) pr[ii] = static_cast<double>(b(ii));

	FromRSFToCSR_Real_1_Sym(nb, ig, &sz_ia, &sz_ja);

	ia = new long long int[sz_ia];
	ja = new long long int[sz_ja];
	a = new double[sz_ja];

	FromRSFToCSR_Real_2_Sym(nb, ig, jg, di, ggl, ia, ja, a);

	for (i = 0; i < sz_ia; i++) ia[i]++;
	for (i = 0; i < sz_ja; i++) ja[i]++;

	if (ig) { delete[] ig; ig = NULL; }
	if (jg) { delete[] jg; jg = NULL; }
	if (di) { delete[] di; di = NULL; }
	if (ggl) { delete[] ggl; ggl = NULL; }


	// PARDISO
	n = nb;
	x = new double[nb];
	perm = new long long int[nb];

	PARDISO_64(
		pt,			// 1
		&maxfct,	// 2
		&mnum,		// 3
		&mtype,		// 4
		&phase,		// 5
		&n,			// 6
		a,			// 7
		ia,			// 8
		ja,			// 9
		perm,		// 10
		&nrhs,		// 11
		iparm64,	// 12
		&msglvl,	// 13
		pr,			// 14
		x,			// 15
		&error);	// 16

	std::cout << "Error status " << error << std::endl;
	Vector ans(x, nb);

	phase = -1;

	PARDISO_64(
		pt,
		&maxfct,
		&mnum,
		&mtype,
		&phase,
		&n,
		a,
		ia,
		ja,
		perm,
		&nrhs,
		iparm64,
		&msglvl,
		pr,
		x,
		&error);

	if (a) { delete[] a;  a = NULL; }
	if (x) { delete[] x;  x = NULL; }
	if (pr) { delete[] pr; pr = NULL; }
	if (ia) { delete[] ia; ia = NULL; }
	if (ja) { delete[] ja; ja = NULL; }
	if (perm) { delete[] perm; perm = NULL; }
	return ans;
}
*/
#pragma endregion