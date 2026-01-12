#include "pch.h"
#include "Include/BasisFunctions.h"

auto BasisFunctions::w(const double_t& tau) -> double_t { return tau; }
auto BasisFunctions::w_(const double_t& tau) -> double_t { return 1.0 - tau; }

auto
BasisFunctions::q4(const std::vector<double_t>& q
				 , const std::vector<std::shared_ptr<IPoint>>& points
				 , const double_t& r
				 , const double_t& z)->double_t {
	
	decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
	decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);

	decltype(auto) tau_r = (r - p0->r) / (p3->r - p0->r);
	decltype(auto) tau_z = (z - p0->z) / (p3->z - p0->z);

	return q[0] * w_(tau_r) * w_(tau_z) + q[1] * w (tau_r) * w_(tau_z) +
		   q[2] * w_(tau_r) * w (tau_z) + q[3] * w (tau_r) * w (tau_z);
}