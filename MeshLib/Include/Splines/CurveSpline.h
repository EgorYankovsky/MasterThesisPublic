#pragma once
#include "ICurveSpline.h"

class CurveSpline final : public ICurveSpline {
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
	
	//static auto create_ptr(const std::vector<std::shared_ptr<IPoint>>& points,
	//					   const std::vector<std::array<double_t, 3>>& derivative_coeffs,
	//					   const std::vector<double_t>& t) -> std::shared_ptr<CurveSpline> {
	//	if (points.size() != derivative_coeffs.size() ||
	//		points.size() != t.size()) {
	//		// Write alert
	//		return std::make_shared<CurveSpline>();
	//	}
	//	return std::make_shared<CurveSpline>(points, derivative_coeffs, t);
	//}

	auto count(double_t t) const -> std::shared_ptr<PointXYZ> override;

	~CurveSpline() {}
};

static auto generate_deriv(const std::vector<std::shared_ptr<IPoint>>&, const std::vector<double_t>&) -> std::vector<std::array<double_t, 3>>;
static auto generate_t(const std::vector<std::shared_ptr<IPoint>>&) -> std::vector<double_t>;