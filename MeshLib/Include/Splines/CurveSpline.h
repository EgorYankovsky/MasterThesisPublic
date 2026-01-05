#pragma once
#include "IParametricSpline.h"

static auto generate_deriv(const std::vector<std::shared_ptr<IPoint>>& points, const std::vector<double_t>& t) -> std::vector<std::array<double_t, 3>> {
	try {
		if (points.size() != t.size()) throw std::exception("Different sizes array of points and array of t.");
		std::vector<std::array<double_t, 3>> ans{};
		if (points.size() == 2) {
			decltype(auto) der1 = -1.0 / (t[1] - t[0]);
			decltype(auto) der2 = 1.0 / (t[1] - t[0]);
			decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
			decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(points[1]);
			double_t x_0(pnt1->x * der1 + pnt2->x * der2),
					 y_0(pnt1->y * der1 + pnt2->y * der2),
					 z_0(pnt1->z * der1 + pnt2->z * der2);
			ans.push_back({ 0.0, 0.0, 0.0 });
			ans.push_back({ 0.0, 0.0, 0.0 });
			return ans;
		}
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
				hi = *t.rbegin() - *(t.rbegin() + 1);
				hi_1 = *(t.rbegin() + 1) - *(t.rbegin() + 2);
				li = -1.0 * (hi / (hi_1 * (hi_1 + hi)));
				ci = -1.0 * ((hi_1 - hi) / (hi_1 * hi));
				ri = (hi_1 / (hi * (hi_1 + hi)));
				decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(*(points.rbegin() + 2));
				decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(*(points.rbegin() + 1));
				decltype(auto) pnt3 = std::dynamic_pointer_cast<PointXYZ>(*(points.rbegin()));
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

static auto generate_t(const std::vector<std::shared_ptr<IPoint>>& points) -> std::vector<double_t> {
	try {
		std::vector<double_t> lens{ 0.0 };
		double_t len_sum(0.0);
		for (size_t i(0); i < points.size() - 1; ++i) {
			decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(points[i]);
			decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(points[i + 1]);
			double_t len_i = sqrt(pow(pnt2->x - pnt1->x, 2) +
				pow(pnt2->y - pnt1->y, 2) +
				pow(pnt2->z - pnt1->z, 2));
			lens.push_back(len_i + *lens.rbegin());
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

class MESHES_API CurveSpline final : public IParametricSpline {
private:

	inline auto phi0(double_t e) const noexcept -> double_t { return 1.0 - 3.0*e*e + 2.0*e*e*e; }
	inline auto phi1(double_t e) const noexcept -> double_t { return e - 2.0 * e*e + e*e*e; }
	inline auto phi2(double_t e) const noexcept -> double_t { return 3.0*e*e - 2.0*e*e*e; }
	inline auto phi3(double_t e) const noexcept -> double_t { return -1.0*e*e + e*e*e; }

	std::vector<std::shared_ptr<IPoint>> _points;
	std::vector<std::array<double_t, 3>> _derivative_coeffs;
	std::vector<double_t> _t;

	CurveSpline() :	_points({}), _derivative_coeffs({}), _t({}) { }

	CurveSpline(const std::vector<std::shared_ptr<IPoint>>& points, 
				const std::vector<std::array<double_t, 3>>& derivative_coeffs, 
				const std::vector<double_t>& t) :
				_points(points), _derivative_coeffs(derivative_coeffs), _t(t) {}
public:
	static auto create(const std::vector<std::shared_ptr<IPoint>>& points,
					   const std::vector<std::array<double_t, 3>>& derivative_coeffs,
					   const std::vector<double_t>& t) -> CurveSpline {
		if (points.size() != derivative_coeffs.size() ||
			points.size() != t.size()) {
			// Write alert
			return CurveSpline();
		}
		return CurveSpline(points, derivative_coeffs, t);
	}

	static auto create(const std::vector<std::shared_ptr<IPoint>>& points,
					   const std::vector<double_t>& t) -> CurveSpline {
		if (points.size() != t.size()) {
			// Write alert
			return CurveSpline();
		}
		decltype(auto) derivative_coeffs = generate_deriv(points, t);
		return CurveSpline(points, derivative_coeffs, t);
	}
	
	static auto create(const std::vector<std::shared_ptr<IPoint>>& points) -> CurveSpline {
		try {
			decltype(auto) t = generate_t(points);
			decltype(auto) deriv = generate_deriv(points, t);
			return CurveSpline(points, deriv, t);
		}
		catch (const std::exception&) {
			// Write error
			return CurveSpline();
		}
	}

	auto count(double_t t) const -> std::shared_ptr<PointXYZ> override;

	~CurveSpline() {}
};