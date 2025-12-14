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

auto 
generate_deriv(const std::vector<std::shared_ptr<IPoint>>& points, const std::vector<double_t>& t) -> std::vector<std::array<double_t, 3>> {
	try {
		if (points.size() != t.size()) throw std::exception("Different sizes array of points and array of t.");
		std::vector<std::array<double_t, 3>> ans{};
		for (size_t i(0); i < points.size(); ++i) {
			double_t li(0.0), ci(0.0), ri(0.0);
			double_t hi_1(0.0), hi(0.0);
			if (i == 0) {
				hi = t[2] - t[1];
				hi_1 = t[1] - t[0];
				li = -1.0 * (hi / (hi_1 * (hi_1 + hi)));
				ci = -1.0 * ((hi_1 - hi) / (hi_1 * hi));
				ri = (hi_1 / (hi * (hi_1 + hi)));
				decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
				decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(points[1]);
				decltype(auto) pnt3 = std::dynamic_pointer_cast<PointXYZ>(points[2]);
				double_t x_0(pnt1->x * li + pnt2->x * ci + pnt3->x * ri),
				         y_0(pnt1->y * li + pnt2->y * ci + pnt3->y * ri),
				         z_0(pnt1->z * li + pnt2->z * ci + pnt3->z * ri);
				ans.push_back({ x_0, y_0, z_0 });
			}
			else if (i == points.size() - 1) {
				hi = *t.rbegin() - *(t.rbegin() - 1);
				hi_1 = *(t.rbegin() - 1) - *(t.rbegin() - 2);
				li = -1.0 * (hi / (hi_1 * (hi_1 + hi)));
				ci = -1.0 * ((hi_1 - hi) / (hi_1 * hi));
				ri = (hi_1 / (hi * (hi_1 + hi)));
				decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(*points.rbegin());
				decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(*(points.rbegin() - 1));
				decltype(auto) pnt3 = std::dynamic_pointer_cast<PointXYZ>(*(points.rbegin() - 2));
				double_t x_0(pnt1->x * li + pnt2->x * ci + pnt3->x * ri),
						 y_0(pnt1->y * li + pnt2->y * ci + pnt3->y * ri),
						 z_0(pnt1->z * li + pnt2->z * ci + pnt3->z * ri);
				ans.push_back({ x_0, y_0, z_0 });
			}
			else {
				hi = t[i + 1] - t[i];
				hi_1 = t[i] - t[i - 1];
				li = -1.0 * (hi / (hi_1 * (hi_1 + hi)));
				ci = -1.0 * ((hi_1 - hi) / (hi_1 * hi));
				ri = (hi_1 / (hi * (hi_1 + hi)));
				decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(points[i - 1]);
				decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(points[i]);
				decltype(auto) pnt3 = std::dynamic_pointer_cast<PointXYZ>(points[i + 1]);
				double_t x_0(pnt1->x * li + pnt2->x * ci + pnt3->x * ri),
						 y_0(pnt1->y * li + pnt2->y * ci + pnt3->y * ri),
						 z_0(pnt1->z * li + pnt2->z * ci + pnt3->z * ri);
				ans.push_back({ x_0, y_0, z_0 });
			}
		}
		return ans;
	}
	catch (const std::exception&) {
		return std::vector<std::array<double_t, 3>>();
	}
}

auto 
generate_t(const std::vector<std::shared_ptr<IPoint>>& points) -> std::vector<double_t> {
	try {
		std::vector<double_t> lens{};
		double_t len_sum(0.0);
		for (size_t i(0); i < points.size() - 1; ++i) {
			decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(points[i]);
			decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(points[i + 1]);
			double_t len_i = sqrt(pow(pnt2->x - pnt1->x, 2) +
				pow(pnt2->y - pnt1->y, 2) +
				pow(pnt2->z - pnt1->z, 2));
			lens.push_back(len_i);
			len_sum += len_i;
		}
		std::vector<double_t> t{};
		for (const auto& li : lens) t.push_back(li / len_sum);
		return t;
	}
	catch (const std::exception&) {
		return std::vector<double_t>();
	}
}
