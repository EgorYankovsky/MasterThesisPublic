#include "pch.h"
#include "Include/Splines/ThinPlateSpline.h"

void 
ThinPlateSpline::generate_matrix(DenseMatrix& M, const std::vector<std::shared_ptr<IPoint>>& points) {
	auto rho = [](const double_t& r) -> double_t { return abs(r) > 1e-10 ? r * r * log(r) : 0; };
	for (size_t i(0); i < points.size(); ++i) {
		for (size_t j(i + 1); j < points.size(); ++j) {

			decltype(auto) pnt_i = std::dynamic_pointer_cast<PointXYZ>(points[i]);
			decltype(auto) pnt_j = std::dynamic_pointer_cast<PointXYZ>(points[j]);
			double_t r = sqrt(pow(pnt_i->x - pnt_j->x, 2) + pow(pnt_i->y - pnt_j->y, 2));

			M(i, j) = rho(r);
			M(j, i) = M(i, j);
		}
	}

	for (size_t i(0); i < points.size(); ++i) {
		decltype(auto) pnt_i = std::dynamic_pointer_cast<PointXYZ>(points[i]);
		M(i, points.size()) = 1.0; M(points.size(), i) = 1.0;
		M(i, points.size() + 1) = pnt_i->x; M(points.size() + 1, i) = pnt_i->x;
		M(i, points.size() + 2) = pnt_i->y; M(points.size() + 2, i) = pnt_i->y;
	}
}

void 
ThinPlateSpline::generate_vector(Vector& V, const std::vector<std::shared_ptr<IPoint>>& points) {
	for (size_t i(0); i < V.get_size(); ++i) {
		if (i < points.size()) {
			decltype(auto) pnt_i = std::dynamic_pointer_cast<PointXYZ>(points[i]);
			V(i) = pnt_i->z;
		}
		else V(i) = 0.0;
	}
}

auto
ThinPlateSpline::create(const std::vector<std::shared_ptr<IPoint>>& points) -> ThinPlateSpline {
	DenseMatrix A(points.size() + 3);
	Vector b(points.size() + 3);
	Vector x(points.size() + 3);

	generate_matrix(A, points);
	generate_vector(b, points);

	decltype(auto) slvr = std::make_unique<Gauss>();

	x = slvr->solve(A, b);

	std::vector<double_t> lambda(points.size());

	for (size_t i(0); i < lambda.size(); ++i) lambda[i] = x(i);
	return ThinPlateSpline(points, lambda, x(points.size()), x(points.size() + 1), x(points.size() + 2));
}

auto 
ThinPlateSpline::count(const double_t& t0, const double_t& t1) const -> double_t {
	auto rho = [](const double_t& r) -> double_t { return abs(r) <= 1e-10 ? 0 : r * r * log(r); };

	double_t ans(_d0 + t0 * _d1 + t1 * _d2);

	for (size_t i(0); i < _points.size(); ++i) {
		decltype(auto) pnt_i = std::dynamic_pointer_cast<PointXYZ>(_points[i]);
		ans += _lambda[i] * rho(sqrt(pow((pnt_i->x - t0), 2) + pow((pnt_i->y - t1), 2)));
	}

	return ans;
}