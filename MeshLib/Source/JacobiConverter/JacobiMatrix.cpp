#include "pch.h"
#include "Include/JacobiConverter/JacobiMatrix.h"

auto 
JacobiMatrix::get_at(const size_t& i, const size_t& j) -> std::function<double(double, double, double)> {
	
	if (i == 0 and j == 0) return dxde;
	if (i == 0 and j == 1) return dyde;
	if (i == 0 and j == 2) return dzde;
	
	if (i == 1 and j == 0) return dxdn;
	if (i == 1 and j == 1) return dydn;
	if (i == 1 and j == 2) return dzdn;
	
	if (i == 2 and j == 0) return dxdc;
	if (i == 2 and j == 1) return dydc;
	if (i == 2 and j == 2) return dzdc;
}

auto 
JacobiMatrix::operator()(const size_t& i, const size_t& j) -> std::function<double(double, double, double)> {
	return get_at(i, j);
}

auto 
JacobiMatrix::get_at_inverse(const size_t& i, const size_t& j) -> std::function<double(double, double, double)> {
	if (i == 0 and j == 0)
		return [this](double t0, double t1, double t2) { return (dydn(t0, t1, t2) * dzdc(t0, t1, t2) -
																 dydc(t0, t1, t2) * dzdn(t0, t1, t2))
																 / det()(t0, t1, t2); };
	if (i == 0 and j == 1)
		return [this](double t0, double t1, double t2) { return (dydc(t0, t1, t2) * dzde(t0, t1, t2) -
																 dyde(t0, t1, t2) * dzdc(t0, t1, t2))
															     / det()(t0, t1, t2); };
	if (i == 0 and j == 2)
		return [this](double t0, double t1, double t2) { return (dyde(t0, t1, t2) * dzdn(t0, t1, t2) -
															     dydn(t0, t1, t2) * dzde(t0, t1, t2))
															     / det()(t0, t1, t2); };

	if (i == 1 and j == 0)
		return [this](double t0, double t1, double t2) { return (dxdc(t0, t1, t2) * dzdn(t0, t1, t2) -
															     dxdn(t0, t1, t2) * dzdc(t0, t1, t2))
															     / det()(t0, t1, t2); };
	if (i == 1 and j == 1)
		return [this](double t0, double t1, double t2) { return (dxde(t0, t1, t2) * dzdc(t0, t1, t2) -
																 dxdc(t0, t1, t2) * dzde(t0, t1, t2))
															     / det()(t0, t1, t2); };
	if (i == 1 and j == 2)
		return [this](double t0, double t1, double t2) { return (dxdn(t0, t1, t2) * dzde(t0, t1, t2) -
																 dxde(t0, t1, t2) * dzdn(t0, t1, t2))
																 / det()(t0, t1, t2); };

	if (i == 2 and j == 0)
		return [this](double t0, double t1, double t2) { return (dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
																 dxdc(t0, t1, t2) * dydn(t0, t1, t2))
															     / det()(t0, t1, t2); };
	if (i == 2 and j == 1)
		return [this](double t0, double t1, double t2) { return (dxdc(t0, t1, t2) * dyde(t0, t1, t2) -
																 dxde(t0, t1, t2) * dydc(t0, t1, t2))
																 / det()(t0, t1, t2); };
	if (i == 2 and j == 2)
		return [this](double t0, double t1, double t2) { return (dxde(t0, t1, t2) * dydn(t0, t1, t2) -
																 dxdn(t0, t1, t2) * dyde(t0, t1, t2))
																 / det()(t0, t1, t2); };
}

auto 
JacobiMatrix::get_at_inverse_no_det(const size_t& i, const size_t& j) -> std::function<double(double, double, double)> {
	if (i == 0 and j == 0)
		return [this](double t0, double t1, double t2) { return (dydn(t0, t1, t2) * dzdc(t0, t1, t2) -
															     dydc(t0, t1, t2) * dzdn(t0, t1, t2)); };
	//if (i == 0 and j == 1)
	//    return [this](double t0, double t1, double t2) { return (dzdn(t0, t1, t2) * dxde(t0, t1, t2) -
	//                                                         dxdn(t0, t1, t2) * dzdc(t0, t1, t2)); };
	if (i == 0 and j == 1)
		return [this](double t0, double t1, double t2) { return (dydc(t0, t1, t2) * dzde(t0, t1, t2) -
															     dyde(t0, t1, t2) * dzdc(t0, t1, t2)); };

	//if (i == 0 and j == 2)
	//    return [this](double t0, double t1, double t2) { return (dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
	//                                                         dydn(t0, t1, t2) * dxdc(t0, t1, t2)); };
	if (i == 0 and j == 2)
		return [this](double t0, double t1, double t2) { return (dyde(t0, t1, t2) * dzdn(t0, t1, t2) -
															     dydn(t0, t1, t2) * dzde(t0, t1, t2)); };

	//if (i == 1 and j == 0)
	//    return [this](double t0, double t1, double t2) { return (dzde(t0, t1, t2) * dydc(t0, t1, t2) -
	//                                                         dyde(t0, t1, t2) * dzdc(t0, t1, t2)); };
	if (i == 1 and j == 0)
		return [this](double t0, double t1, double t2) { return (dxdc(t0, t1, t2) * dzdn(t0, t1, t2) -
															     dxdn(t0, t1, t2) * dzdc(t0, t1, t2)); };
	if (i == 1 and j == 1)
		return [this](double t0, double t1, double t2) { return (dxde(t0, t1, t2) * dzdc(t0, t1, t2) -
															     dxdc(t0, t1, t2) * dzde(t0, t1, t2)); };
	// WRONG. REMAKE AS IT WAS.
	//if (i == 1 and j == 2)
	//    return [this](double t0, double t1, double t2) { return (dxdn(t0, t1, t2) * dzde(t0, t1, t2) -
	//                                                         dxde(t0, t1, t2) * dzdn(t0, t1, t2)); };
	if (i == 1 and j == 2)
		return [this](double t0, double t1, double t2) { return (dxdn(t0, t1, t2) * dzde(t0, t1, t2) -
															     dxde(t0, t1, t2) * dzdn(t0, t1, t2)); };

	//if (i == 2 and j == 0)
	//    return [this](double t0, double t1, double t2) { return (dyde(t0, t1, t2) * dzdn(t0, t1, t2) -
	//                                                         dzde(t0, t1, t2) * dydn(t0, t1, t2)); };
	if (i == 2 and j == 0)
		return [this](double t0, double t1, double t2) { return (dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
															     dxdc(t0, t1, t2) * dydn(t0, t1, t2)); };
	//if (i == 2 and j == 1)
	//    return [this](double t0, double t1, double t2) { return (dzde(t0, t1, t2) * dxdn(t0, t1, t2) -
	//                                                         dxde(t0, t1, t2) * dzdn(t0, t1, t2)); };
	if (i == 2 and j == 1)
		return [this](double t0, double t1, double t2) { return (dxdc(t0, t1, t2) * dyde(t0, t1, t2) -
															     dxde(t0, t1, t2) * dydc(t0, t1, t2)); };
	if (i == 2 and j == 2)
		return [this](double t0, double t1, double t2) { return (dxde(t0, t1, t2) * dydn(t0, t1, t2) -
															     dxdn(t0, t1, t2) * dyde(t0, t1, t2)); };
}

auto 
JacobiMatrix::get_at_transposed(const size_t& i, const size_t& j) -> std::function<double(double, double, double)> { return get_at(j, i); }

auto 
JacobiMatrix::det() -> std::function<double(double, double, double)> {
	return [this](double t0, double t1, double t2) { return
		dxde(t0, t1, t2) * dydn(t0, t1, t2) * dzdc(t0, t1, t2) +
		dyde(t0, t1, t2) * dzdn(t0, t1, t2) * dxdc(t0, t1, t2) +
		dzde(t0, t1, t2) * dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
		dzde(t0, t1, t2) * dydn(t0, t1, t2) * dxdc(t0, t1, t2) -
		dyde(t0, t1, t2) * dxdn(t0, t1, t2) * dzdc(t0, t1, t2) -
		dxde(t0, t1, t2) * dzdn(t0, t1, t2) * dydc(t0, t1, t2); };
}

auto 
JacobiMatrix::det(const double& t0, const double& t1, const double& t2) -> double {
	return dxde(t0, t1, t2) * dydn(t0, t1, t2) * dzdc(t0, t1, t2) +
		   dyde(t0, t1, t2) * dzdn(t0, t1, t2) * dxdc(t0, t1, t2) +
		   dzde(t0, t1, t2) * dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
		   dzde(t0, t1, t2) * dydn(t0, t1, t2) * dxdc(t0, t1, t2) -
		   dyde(t0, t1, t2) * dxdn(t0, t1, t2) * dzdc(t0, t1, t2) -
		   dxde(t0, t1, t2) * dzdn(t0, t1, t2) * dydc(t0, t1, t2);
}

auto 
JacobiMatrix::is_diagonal() const noexcept -> bool {
	return abs(_y[1] - _y[0]) < 1e-16 && abs(_y[3] - _y[2]) < 1e-16 && abs(_y[5] - _y[4]) < 1e-16 && abs(_y[7] - _y[6]) < 1e-16 &&		// dy/de == 0
		   abs(_z[1] - _z[0]) < 1e-16 && abs(_z[3] - _z[2]) < 1e-16 && abs(_z[5] - _z[4]) < 1e-16 && abs(_z[7] - _z[6]) < 1e-16 &&		// dz/de == 0
		   abs(_x[2] - _x[0]) < 1e-16 && abs(_x[3] - _x[1]) < 1e-16 && abs(_x[6] - _x[4]) < 1e-16 && abs(_x[7] - _x[5]) < 1e-16 &&		// dx/dn == 0
		   abs(_z[2] - _z[0]) < 1e-16 && abs(_z[3] - _z[1]) < 1e-16 && abs(_z[6] - _z[4]) < 1e-16 && abs(_z[7] - _z[5]) < 1e-16 &&		// dz/dn == 0
		   abs(_x[4] - _x[0]) < 1e-16 && abs(_x[5] - _x[1]) < 1e-16 && abs(_x[6] - _x[2]) < 1e-16 && abs(_x[7] - _x[3]) < 1e-16 &&		// dx/dc == 0
		   abs(_y[4] - _y[0]) < 1e-16 && abs(_y[5] - _y[1]) < 1e-16 && abs(_y[6] - _y[2]) < 1e-16 && abs(_y[7] - _y[3]) < 1e-16;		// dy/dc == 0
}
