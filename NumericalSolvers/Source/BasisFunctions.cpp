#include "pch.h"
#include "Include/BasisFunctions.h"
#include "Include/CoordinatesConverter.h"

[[maybe_unused]]
auto BasisFunctions::w(const double& tau) -> double { return tau; }

[[maybe_unused]]
auto BasisFunctions::w_(const double& tau) -> double { return 1.0 - tau; }


[[maybe_unused]]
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


[[maybe_unused]]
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

[[maybe_unused]]
auto 
BasisFunctions::q12h(const std::vector<double>& q
				   , const std::vector<std::shared_ptr<IPoint>>& points
				   , const double& eps
				   , const double& eta
				   , const double& zeta) -> std::array<double, 3> {
	
	auto switcher = [](int& num) {
		if (num == 0) num = 0;
		else if (num == 1) num = 3;
		else if (num == 2) num = 8;
		else if (num == 3) num = 11;
		else if (num == 4) num = 1;
		else if (num == 5) num = 2;
		else if (num == 6) num = 9;
		else if (num == 7) num = 10;
		else if (num == 8) num = 4;
		else if (num == 9) num = 5;
		else if (num == 10) num = 6;
		else if (num == 11) num = 7;
		else throw std::exception("Conversation error.");
		};

	auto mv_multiplication = [](const matrix& m, const vector& v) -> vector {
		return vector{ m[0][0] * v[0] + m[0][1] * v[1] + m[0][2] * v[2],
					   m[1][0] * v[0] + m[1][1] * v[1] + m[1][2] * v[2],
					   m[2][0] * v[0] + m[2][1] * v[1] + m[2][2] * v[2] };
		};


	std::array<double, 8> _x{};
	std::array<double, 8> _y{};
	std::array<double, 8> _z{};
	size_t ind(0);
	for (const auto& pnt : points) {
		decltype(auto) conv_point = std::dynamic_pointer_cast<PointXYZ>(pnt);
		_x[ind] = conv_point->x;
		_y[ind] = conv_point->y;
		_z[ind] = conv_point->z;
		++ind;
	}
	//J::SetValues(_x, _y, _z);
	
	throw std::exception("Not implemented");
	//decltype(auto) inverse_Jacobian = coordinates_converter::Jacobian::find_inverse(eps, eta, zeta, _x, _y, _z);
	vector ans{ 0.0, 0.0, 0.0 };

	for (int i = 0; i < 12; ++i) {
		int index = i; switcher(index);
		decltype(auto) phi = vector{ BasisFunction::get_at(i)[0](eps, eta, zeta),
									 BasisFunction::get_at(i)[1](eps, eta, zeta),
									 BasisFunction::get_at(i)[2](eps, eta, zeta) };
		//decltype(auto) psiVector = mv_multiplication(inverse_Jacobian, phi);
		decltype(auto) q_i = q[index];
		//ans[0] += q_i * psiVector[0]; ans[1] += q_i * psiVector[1]; ans[2] += q_i * psiVector[2];
	}

	return ans;
}