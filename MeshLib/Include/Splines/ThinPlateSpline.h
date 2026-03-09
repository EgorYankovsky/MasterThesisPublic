#pragma once
#include "ISurfaceSpline.h"
#include <vector>

static enum AxisParameter
{
	X,
	Y,
	Z
};

/// <summary>
/// Surface spline.
/// Represents as f(u, v) = \sum_0 ^N \lambda_i * r_i ^2 * ln(r_i) + d0 + d1 * u + d2 * v,
/// where r_i = sqrt((u - u0)^2 - (v - v0)^2).
/// 
/// Find coeffs as Ax = b, where
///		( alph | 1 ti0 ti1 )
/// A = ( -----+---------- )
///		( 1	   | 		   )
///		( ti0  |    0	   )
///		( ti1  |		   )
/// alph_i = r_i ^2 * ln(r_i)
/// 
/// b = ( f0, f1, ..., fn, 0, ..., 0)
/// x = ( lambda_0, ..., lambda_n, d0, d1, d2)
/// </summary>
class MESHES_API ThinPlateSpline final : public ISurfaceSpline {
private:

	AxisParameter _axis_parameter;

	std::vector<std::shared_ptr<IPoint>> _points;

	std::vector<double> _lambda;
	double _d0;
	double _d1;
	double _d2;
	ThinPlateSpline() : _lambda({}), _d0(0), _d1(0), _d2(0), _axis_parameter(Z) {}
	ThinPlateSpline(const std::vector<std::shared_ptr<IPoint>>& points
				  , const std::vector<double>& lambda
				  , double d0
				  , double d1
				  , double d2
				  , AxisParameter axis_parameter) 
		: _points(points), _lambda(lambda), _d0(d0), _d1(d1), _d2(d2), _axis_parameter(axis_parameter) {}

	static void generate_matrix(DenseMatrix&, const std::vector<std::shared_ptr<IPoint>>&, const AxisParameter&);
	static void generate_vector(Vector&, const std::vector<std::shared_ptr<IPoint>>&, const AxisParameter&);

public:
	static auto create(const std::vector<std::shared_ptr<IPoint>>&, const AxisParameter&) -> ThinPlateSpline;
	~ThinPlateSpline() {}

	auto count(const double&, const double&) const -> double override;

	// Just for tests.
	inline auto get_lambda() -> std::vector<double> { 
		std::vector<double> ans(_lambda.begin(), _lambda.end());
		ans.push_back(_d0);
		ans.push_back(_d1);
		ans.push_back(_d2);
		return ans; 
	}
};