#include "pch.h"
#include "Include/JacobiConverter/JacobiMatrix.h"

std::array<double, 8> JacobiMatrix::_x = {};
std::array<double, 8> JacobiMatrix::_y = {};
std::array<double, 8> JacobiMatrix::_z = {};

void 
JacobiMatrix::SetValues(const std::array<double_t, 8>& x
					  , const std::array<double_t, 8>& y
					  , const std::array<double_t, 8>& z) {
	_x = x;
	_y = y;
	_z = z;
}

inline auto 
JacobiMatrix::dxde(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eta) * W_(zeta) * (_x[1] - _x[0]) +
					W(eta)  * W_(zeta) * (_x[3] - _x[2]) +
					W_(eta) * W(zeta)  * (_x[5] - _x[4]) +
					W(eta)  * W(zeta)  * (_x[7] - _x[6]));
}

inline auto 
JacobiMatrix::dyde(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eta) * W_(zeta) * (_y[1] - _y[0]) +
					W(eta)  * W_(zeta) * (_y[3] - _y[2]) +
					W_(eta) * W(zeta)  * (_y[5] - _y[4]) +
					W(eta)  * W(zeta)  * (_y[7] - _y[6]));
}

inline auto 
JacobiMatrix::dzde(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eta) * W_(zeta) * (_z[1] - _z[0]) +
					W(eta)  * W_(zeta) * (_z[3] - _z[2]) +
					W_(eta) * W(zeta)  * (_z[5] - _z[4]) +
					W(eta)  * W(zeta)  * (_z[7] - _z[6]));
}

inline auto 
JacobiMatrix::dxdn(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eps) * W_(zeta) * (_x[2] - _x[0]) +
					W(eps)  * W_(zeta) * (_x[3] - _x[1]) +
					W_(eps) * W(zeta)  * (_x[6] - _x[4]) +
					W(eps)  * W(zeta)  * (_x[7] - _x[5]));
}

inline auto 
JacobiMatrix::dydn(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eps) * W_(zeta) * (_y[2] - _y[0]) +
					W(eps)  * W_(zeta) * (_y[3] - _y[1]) +
					W_(eps) * W(zeta)  * (_y[6] - _y[4]) +
					W(eps)  * W(zeta)  * (_y[7] - _y[5]));
}

inline auto 
JacobiMatrix::dzdn(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eps) * W_(zeta) * (_z[2] - _z[0]) +
					W(eps)  * W_(zeta) * (_z[3] - _z[1]) +
					W_(eps) * W(zeta)  * (_z[6] - _z[4]) +
					W(eps)  * W(zeta)  * (_z[7] - _z[5]));
}

inline auto 
JacobiMatrix::dxdc(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eps) * W_(eta) * (_x[4] - _x[0]) +
					W(eps)  * W_(eta) * (_x[5] - _x[1]) +
					W_(eps) * W(eta)  * (_x[6] - _x[2]) +
					W(eps)  * W(eta)  * (_x[7] - _x[3]));
}

inline auto 
JacobiMatrix::dydc(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eps) * W_(eta) * (_y[4] - _y[0]) +
					W(eps)  * W_(eta) * (_y[5] - _y[1]) +
					W_(eps) * W(eta)  * (_y[6] - _y[2]) +
					W(eps)  * W(eta)  * (_y[7] - _y[3]));
}

inline auto 
JacobiMatrix::dzdc(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t {
	return 0.125 * (W_(eps) * W_(eta) * (_z[4] - _z[0]) +
					W(eps)  * W_(eta) * (_z[5] - _z[1]) +
					W_(eps) * W(eta)  * (_z[6] - _z[2]) +
					W(eps)  * W(eta)  * (_z[7] - _z[3]));
}

auto 
JacobiMatrix::GetValueAt(const size_t& i, const size_t& j) -> std::function<double_t(double_t, double_t, double_t)> {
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
JacobiMatrix::GetValueAtInverse(const size_t& i, const size_t& j) -> std::function<double_t(double_t, double_t, double_t)> {
	if (i == 0 and j == 0)
		return [](double_t t0, double_t t1, double_t t2) { return (dydn(t0, t1, t2) * dzdc(t0, t1, t2) -
																   dydc(t0, t1, t2) * dzdn(t0, t1, t2))
																 / GetDeterminant()(t0, t1, t2); };
	if (i == 0 and j == 1)
		return [](double_t t0, double_t t1, double_t t2) { return (dydc(t0, t1, t2) * dzde(t0, t1, t2) -
																   dyde(t0, t1, t2) * dzdc(t0, t1, t2))
															     / GetDeterminant()(t0, t1, t2); };
	if (i == 0 and j == 2)
		return [](double_t t0, double_t t1, double_t t2) { return (dyde(t0, t1, t2) * dzdn(t0, t1, t2) -
															       dydn(t0, t1, t2) * dzde(t0, t1, t2))
															     / GetDeterminant()(t0, t1, t2); };

	if (i == 1 and j == 0)
		return [](double_t t0, double_t t1, double_t t2) { return (dxdc(t0, t1, t2) * dzdn(t0, t1, t2) -
															       dxdn(t0, t1, t2) * dzdc(t0, t1, t2))
															     / GetDeterminant()(t0, t1, t2); };
	if (i == 1 and j == 1)
		return [](double_t t0, double_t t1, double_t t2) { return (dxde(t0, t1, t2) * dzdc(t0, t1, t2) -
																   dxdc(t0, t1, t2) * dzde(t0, t1, t2))
															     / GetDeterminant()(t0, t1, t2); };
	if (i == 1 and j == 2)
		return [](double_t t0, double_t t1, double_t t2) { return (dxdn(t0, t1, t2) * dzde(t0, t1, t2) -
																   dxde(t0, t1, t2) * dzdn(t0, t1, t2))
																 / GetDeterminant()(t0, t1, t2); };

	if (i == 2 and j == 0)
		return [](double_t t0, double_t t1, double_t t2) { return (dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
																   dxdc(t0, t1, t2) * dydn(t0, t1, t2))
															     / GetDeterminant()(t0, t1, t2); };
	if (i == 2 and j == 1)
		return [](double_t t0, double_t t1, double_t t2) { return (dxdc(t0, t1, t2) * dyde(t0, t1, t2) -
																   dxde(t0, t1, t2) * dydc(t0, t1, t2))
																 / GetDeterminant()(t0, t1, t2); };
	if (i == 2 and j == 2)
		return [](double_t t0, double_t t1, double_t t2) { return (dxde(t0, t1, t2) * dydn(t0, t1, t2) -
																   dxdn(t0, t1, t2) * dyde(t0, t1, t2))
																 / GetDeterminant()(t0, t1, t2); };
}

auto 
JacobiMatrix::GetValueAtInverseNoDet(const size_t& i, const size_t& j) -> std::function<double_t(double_t, double_t, double_t)> {
	if (i == 0 and j == 0)
		return [](double_t t0, double_t t1, double_t t2) { return (dydn(t0, t1, t2) * dzdc(t0, t1, t2) -
															       dydc(t0, t1, t2) * dzdn(t0, t1, t2)); };
	//if (i == 0 and j == 1)
	//    return [](double_t t0, double_t t1, double_t t2) { return (dzdn(t0, t1, t2) * dxde(t0, t1, t2) -
	//                                                         dxdn(t0, t1, t2) * dzdc(t0, t1, t2)); };
	if (i == 0 and j == 1)
		return [](double_t t0, double_t t1, double_t t2) { return (dydc(t0, t1, t2) * dzde(t0, t1, t2) -
															       dyde(t0, t1, t2) * dzdc(t0, t1, t2)); };

	//if (i == 0 and j == 2)
	//    return [](double_t t0, double_t t1, double_t t2) { return (dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
	//                                                         dydn(t0, t1, t2) * dxdc(t0, t1, t2)); };
	if (i == 0 and j == 2)
		return [](double_t t0, double_t t1, double_t t2) { return (dyde(t0, t1, t2) * dzdn(t0, t1, t2) -
															       dydn(t0, t1, t2) * dzde(t0, t1, t2)); };

	//if (i == 1 and j == 0)
	//    return [](double_t t0, double_t t1, double_t t2) { return (dzde(t0, t1, t2) * dydc(t0, t1, t2) -
	//                                                         dyde(t0, t1, t2) * dzdc(t0, t1, t2)); };
	if (i == 1 and j == 0)
		return [](double_t t0, double_t t1, double_t t2) { return (dxdc(t0, t1, t2) * dzdn(t0, t1, t2) -
															       dxdn(t0, t1, t2) * dzdc(t0, t1, t2)); };
	if (i == 1 and j == 1)
		return [](double_t t0, double_t t1, double_t t2) { return (dxde(t0, t1, t2) * dzdc(t0, t1, t2) -
															       dxdc(t0, t1, t2) * dzde(t0, t1, t2)); };
	// WRONG. REMAKE AS IT WAS.
	//if (i == 1 and j == 2)
	//    return [](double_t t0, double_t t1, double_t t2) { return (dxdn(t0, t1, t2) * dzde(t0, t1, t2) -
	//                                                         dxde(t0, t1, t2) * dzdn(t0, t1, t2)); };
	if (i == 1 and j == 2)
		return [](double_t t0, double_t t1, double_t t2) { return (dxdn(t0, t1, t2) * dzde(t0, t1, t2) -
															       dxde(t0, t1, t2) * dzdn(t0, t1, t2)); };

	//if (i == 2 and j == 0)
	//    return [](double_t t0, double_t t1, double_t t2) { return (dyde(t0, t1, t2) * dzdn(t0, t1, t2) -
	//                                                         dzde(t0, t1, t2) * dydn(t0, t1, t2)); };
	if (i == 2 and j == 0)
		return [](double_t t0, double_t t1, double_t t2) { return (dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
															       dxdc(t0, t1, t2) * dydn(t0, t1, t2)); };
	//if (i == 2 and j == 1)
	//    return [](double_t t0, double_t t1, double_t t2) { return (dzde(t0, t1, t2) * dxdn(t0, t1, t2) -
	//                                                         dxde(t0, t1, t2) * dzdn(t0, t1, t2)); };
	if (i == 2 and j == 1)
		return [](double_t t0, double_t t1, double_t t2) { return (dxdc(t0, t1, t2) * dyde(t0, t1, t2) -
															       dxde(t0, t1, t2) * dydc(t0, t1, t2)); };
	if (i == 2 and j == 2)
		return [](double_t t0, double_t t1, double_t t2) { return (dxde(t0, t1, t2) * dydn(t0, t1, t2) -
															       dxdn(t0, t1, t2) * dyde(t0, t1, t2)); };
}

auto 
JacobiMatrix::GetValueAtTransposed(const size_t& i, const size_t& j) -> std::function<double_t(double_t, double_t, double_t)> { return GetValueAt(j, i); }

auto 
JacobiMatrix::GetDeterminant() -> std::function<double_t(double_t, double_t, double_t)> {
	return [](double_t t0, double_t t1, double_t t2) { return
		dxde(t0, t1, t2) * dydn(t0, t1, t2) * dzdc(t0, t1, t2) +
		dyde(t0, t1, t2) * dzdn(t0, t1, t2) * dxdc(t0, t1, t2) +
		dzde(t0, t1, t2) * dxdn(t0, t1, t2) * dydc(t0, t1, t2) -
		dzde(t0, t1, t2) * dydn(t0, t1, t2) * dxdc(t0, t1, t2) -
		dyde(t0, t1, t2) * dxdn(t0, t1, t2) * dzdc(t0, t1, t2) -
		dxde(t0, t1, t2) * dzdn(t0, t1, t2) * dydc(t0, t1, t2); };
}
