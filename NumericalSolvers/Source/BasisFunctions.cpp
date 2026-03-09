#include "pch.h"
#include "Include/BasisFunctions.h"

auto BasisFunctions::w(const double& tau) -> double { return tau; }
auto BasisFunctions::w_(const double& tau) -> double { return 1.0 - tau; }

auto
BasisFunctions::q4(const std::vector<double>& q
				 , const std::vector<std::shared_ptr<IPoint>>& points
				 , const double& r
				 , const double& z)->double {
	
	decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
	decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);

	decltype(auto) tau_r = (r - p0->r) / (p3->r - p0->r);
	decltype(auto) tau_z = (z - p0->z) / (p3->z - p0->z);

	return q[0] * w_(tau_r) * w_(tau_z) + q[1] * w (tau_r) * w_(tau_z) +
		   q[2] * w_(tau_r) * w (tau_z) + q[3] * w (tau_r) * w (tau_z);
}


auto
BasisFunctions::q12(const std::vector<double>& q
				  , const std::vector<std::shared_ptr<IPoint>>& points
				  , const double& x
				  , const double& y
				  , const double& z) -> std::array<double, 3> {

	decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
	decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);

	decltype(auto) tau_x = (x - p0->x) / (p7->x - p0->x);
	decltype(auto) tau_y = (y - p0->y) / (p7->y - p0->y);
	decltype(auto) tau_z = (z - p0->z) / (p7->z - p0->z);

	return std::array<double, 3> {q[0] * w_(tau_y)* w_(tau_z) + q[1] * w(tau_y) * w_(tau_z) +
									q[2] * w_(tau_y) * w(tau_z) + q[3] * w(tau_y) * w(tau_z),
									q[4] * w_(tau_x)* w_(tau_z) + q[5] * w(tau_x) * w_(tau_z) +
									q[6] * w_(tau_x) * w(tau_z) + q[7] * w(tau_x) * w(tau_z), 
									q[8] * w_(tau_x)* w_(tau_y) + q[9] * w(tau_x) * w_(tau_y) +
									q[10] * w_(tau_x) * w(tau_y) + q[11] * w(tau_x) * w(tau_y)};
}