#include "pch.h"
#include "../../Include/Splines/CurveSpline.h"

auto 
CurveSpline::count(double_t t) const -> std::shared_ptr<PointXYZ> {
	try {
		double_t ans_x(0.0), ans_y(0.0), ans_z(0.0);
		size_t ind1(0), ind2(0);
		double_t h(0.0);
		for (size_t i(0); i < _t.size() - 1; ++i)
			if (_t[i] <= t && t <= _t[i + 1]) {
				ind1 = i;
				ind2 = i + 1;
				h = _t[i + 1] - _t[i];
			}
	
		decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(_points[ind1]);
		decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(_points[ind2]);
	
		double_t eps = (t - _t[ind1]) / h;
		double_t a(phi0(eps)), b(phi1(eps)),
				 c(phi2(eps)), d(phi3(eps));
		ans_x = pnt1->x * a + _derivative_coeffs[ind1][0] * h * b +
				pnt2->x * c + _derivative_coeffs[ind2][0] * h * d;
		ans_y = pnt1->y * a + _derivative_coeffs[ind1][1] * h * b +
				pnt2->y * c + _derivative_coeffs[ind2][1] * h * d;
		ans_z = pnt1->z * a + _derivative_coeffs[ind1][2] * h * b +
				pnt2->z * c + _derivative_coeffs[ind2][2] * h * d;
		return std::make_shared<PointXYZ>(ans_x, ans_y, ans_z);
	}
	catch (const std::exception&) {
		return std::make_shared<PointXYZ>(0.0, 0.0, 0.0);
	}
}