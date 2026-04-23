#pragma once
#include <vector>

#include "IParametricSpline.h"

static auto generate_t1(const std::vector<std::shared_ptr<IPoint>>& points) -> std::vector<double> {
	try {
		std::vector<double> lens{ 0.0 };
		double len_sum(0.0);
		for (size_t i(0); i < points.size() - 1; ++i) {
			decltype(auto) pnt1 = std::dynamic_pointer_cast<PointXYZ>(points[i]);
			decltype(auto) pnt2 = std::dynamic_pointer_cast<PointXYZ>(points[i + 1]);
			double len_i = sqrt(pow(pnt2->x - pnt1->x, 2) +
				pow(pnt2->y - pnt1->y, 2) +
				pow(pnt2->z - pnt1->z, 2));
			lens.push_back(len_i + *lens.rbegin());
			len_sum += len_i;
		}
		std::vector<double> t{};
		for (const auto& li : lens) t.push_back(li / len_sum);
		return t;
	}
	catch (const std::exception&) {
		return std::vector<double>();
	}
}

class MESHES_API LineSpline final : public IParametricSpline {
private:

	inline auto phi0(double e) const noexcept -> double { return 1.0 - e; }
	inline auto phi1(double e) const noexcept -> double { return e; }
	
	std::vector<std::shared_ptr<IPoint>> _points;
	std::vector<double> _t;

	LineSpline() :	_points({}), _t({}) { }

	LineSpline(const std::vector<std::shared_ptr<IPoint>>& points, 
			   const std::vector<double>& t) : _points(points), _t(t) {}
public:

	static auto create(const std::vector<std::shared_ptr<IPoint>>& points,
					   const std::vector<double>& t) -> LineSpline {
		if (points.size() != t.size()) {
			// Write alert
			return LineSpline();
		}
		return LineSpline(points, t);
	}
	
	static auto create(const std::vector<std::shared_ptr<IPoint>>& points) -> LineSpline {
		try {
			decltype(auto) t = generate_t1(points);
			return LineSpline(points, t);
		}
		catch (const std::exception&) {
			// Write error
			return LineSpline();
		}
	}

	auto count(double t) const -> std::shared_ptr<PointXYZ> override;

	~LineSpline() {}
};