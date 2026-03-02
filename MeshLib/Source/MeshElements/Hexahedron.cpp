#include "pch.h"
#include "Include/MeshElements/Hexahedron.h"

void 
MeshElements::Hexahedron::declare_locals(const std::vector<std::shared_ptr<IPoint>>& points
									   , std::array<double_t, 8>& x
									   , std::array<double_t, 8>& y
									   , std::array<double_t, 8>& z) {
	size_t indx(0);
	for (const auto& pnt : points) {
		decltype(auto) pnt_xyz = std::dynamic_pointer_cast<PointXYZ>(pnt);
		x[indx] = pnt_xyz->x;
		y[indx] = pnt_xyz->y;
		z[indx] = pnt_xyz->z;
		++indx;
	}
}

auto
MeshElements::Hexahedron::generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	DenseMatrix M(12);

	std::array<double_t, 8> _x = {};
	std::array<double_t, 8> _y = {};
	std::array<double_t, 8> _z = {};

	declare_locals(points, _x, _y, _z);
	J::SetValues(_x, _y, _z);

	for (size_t i(0); i < _local_matrix_size; ++i) {
		for (size_t j(0); j < _local_matrix_size; ++j) {

			auto rotPhi_i = BasisFunction::get_rot_at(i);
			auto rotPhi_j = BasisFunction::get_rot_at(j);

			std::array < std::function<double_t(double_t, double_t, double_t)>, 3> v1{
				J::GetValueAtTransposed(0, 0) * rotPhi_i[0] + J::GetValueAtTransposed(0, 1) * rotPhi_i[1] + J::GetValueAtTransposed(0, 2) * rotPhi_i[2],
				J::GetValueAtTransposed(1, 0) * rotPhi_i[0] + J::GetValueAtTransposed(1, 1) * rotPhi_i[1] + J::GetValueAtTransposed(1, 2) * rotPhi_i[2],
				J::GetValueAtTransposed(2, 0) * rotPhi_i[0] + J::GetValueAtTransposed(2, 1) * rotPhi_i[1] + J::GetValueAtTransposed(2, 2) * rotPhi_i[2],
			};

			std::array < std::function<double_t(double_t, double_t, double_t)>, 3> v2{
				J::GetValueAtTransposed(0, 0) * rotPhi_j[0] + J::GetValueAtTransposed(0, 1) * rotPhi_j[1] + J::GetValueAtTransposed(0, 2) * rotPhi_j[2],
				J::GetValueAtTransposed(1, 0) * rotPhi_j[0] + J::GetValueAtTransposed(1, 1) * rotPhi_j[1] + J::GetValueAtTransposed(1, 2) * rotPhi_j[2],
				J::GetValueAtTransposed(2, 0) * rotPhi_j[0] + J::GetValueAtTransposed(2, 1) * rotPhi_j[1] + J::GetValueAtTransposed(2, 2) * rotPhi_j[2],
			};

			//for (size_t ii(0); ii < 3; ++ii) {
			//	for (size_t jj(0); jj < 3; ++jj) {
			//		v1[ii] = v1[ii] + J::GetValueAtTransposed(ii, jj) * rotPhi_i[jj];
			//		v2[ii] = v2[ii] + J::GetValueAtTransposed(ii, jj) * rotPhi_j[jj];
			//	}
			//}

			for (size_t k(0); k < 3; ++k) M(i, j) += _integ->Integrate((v1[k] * v2[k]) / J::GetDeterminant());
			M(i, j) /= _mu;
		}


		//throw std::exception("Hexahedron::generate_stiffness_matrix not implemented.");
	}
	return M;
}

auto 
MeshElements::Hexahedron::generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	DenseMatrix M(12);

	std::array<double_t, 8> _x = {};
	std::array<double_t, 8> _y = {};
	std::array<double_t, 8> _z = {};

	declare_locals(points, _x, _y, _z);
	J::SetValues(_x, _y, _z);

	for (size_t i(0); i < _local_matrix_size; ++i) {
		for (size_t j(0); j < _local_matrix_size; ++j) {
			//			_values[i][j] = _koef * I::Gauss3((BasisFunction::getAt(i) * BasisFunction::getAt(j) *
			//											   (J::GetValueAtInverseNoDet(0, i / 4) * J::GetValueAtInverseNoDet(0, j / 4) +
			//											    J::GetValueAtInverseNoDet(1, i / 4) * J::GetValueAtInverseNoDet(1, j / 4) +
			//											    J::GetValueAtInverseNoDet(2, i / 4) * J::GetValueAtInverseNoDet(2, j / 4))) / J::GetDeterminant());
			M(i, j) = _sigma * _integ->Integrate((BasisFunction::getAt(i) * BasisFunction::getAt(j) *
				(J::GetValueAtInverseNoDet(0, i / 4) * J::GetValueAtInverseNoDet(0, j / 4) +
					J::GetValueAtInverseNoDet(1, i / 4) * J::GetValueAtInverseNoDet(1, j / 4) +
					J::GetValueAtInverseNoDet(2, i / 4) * J::GetValueAtInverseNoDet(2, j / 4))) / J::GetDeterminant());
		}
	}

	/*
	for (size_t i(0); i < _localMatrixSize; ++i) {
		for (size_t j(0); j < _localMatrixSize; ++j) {
			std::function<double(double, double, double)> f = [](double, double, double) { return 0.0; };
			for (size_t k(0); k < 3; ++k)
				f = f + J::GetValueAtInverse(k, i / 4) * J::GetValueAtInverse(k, j / 4);
			M(i, j) = _sigma * _integ->Integrate(BasisFunction::getAt(i) * BasisFunction::getAt(j) * f);
			//_values[i][j] = _koef * Integration::Gauss3(J::GetDeterminant() * BasisFunction::getAt(i) * 
			//																  BasisFunction::getAt(j) * f);
		}
	}
	*/
	return M;
}

auto 
MeshElements::Hexahedron::generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	throw std::exception("Hexahedron::generate_potential_matrix not implemented.");
}

auto 
MeshElements::Hexahedron::generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	DenseMatrix M(12);

	std::array<double_t, 8> _x = {};
	std::array<double_t, 8> _y = {};
	std::array<double_t, 8> _z = {};

	declare_locals(points, _x, _y, _z);
	J::SetValues(_x, _y, _z);

	for (size_t i(0); i < _local_matrix_size; ++i) {
		for (size_t j(0); j < _local_matrix_size; ++j) {
			std::function<double_t(double_t, double_t, double_t)> f = [](double_t, double_t, double_t) { return 0.0; };
			for (size_t k(0); k < 3; ++k)
				f = f + J::GetValueAtInverse(k, i / 4) * J::GetValueAtInverse(k, j / 4);
			M(i, j) = _integ->Integrate(BasisFunction::getAt(i) * BasisFunction::getAt(j) * f);
			//_values[i][j] = _koef * Integration::Gauss3(J::GetDeterminant() * BasisFunction::getAt(i) * 
			//																  BasisFunction::getAt(j) * f);
		}
	}
	return M;
}

auto 
MeshElements::Hexahedron::generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
										, double_t t
										, std::variant<function2D, function3D> f) -> Vector {
	
	decltype(auto) conv_func = std::get<function3D>(f);
	auto C = generate_C_matrix(points);

	Vector V(12);

	std::array<double_t, 8> _x = {};
	std::array<double_t, 8> _y = {};
	std::array<double_t, 8> _z = {};

	declare_locals(points, _x, _y, _z);
	J::SetValues(_x, _y, _z);

	Vector Vf(12);

	Vf(0) = conv_func(0.5 * (_x[1]+_x[0]), 0.5 * (_y[1]+_y[0]), 0.5 * (_z[1]+_z[0]), t)[0];
	Vf(1) = conv_func(0.5 * (_x[3]+_x[2]), 0.5 * (_y[3]+_y[2]), 0.5 * (_z[3]+_z[2]), t)[0];
	Vf(2) = conv_func(0.5 * (_x[5]+_x[4]), 0.5 * (_y[5]+_y[4]), 0.5 * (_z[5]+_z[4]), t)[0];
	Vf(3) = conv_func(0.5 * (_x[7]+_x[6]), 0.5 * (_y[7]+_y[6]), 0.5 * (_z[7]+_z[6]), t)[0];
	
	Vf(4) = conv_func(0.5 * (_x[2]+_x[0]), 0.5 * (_y[2]+_y[0]), 0.5 * (_z[2]+_z[0]), t)[1];
	Vf(5) = conv_func(0.5 * (_x[3]+_x[1]), 0.5 * (_y[3]+_y[1]), 0.5 * (_z[3]+_z[1]), t)[1];
	Vf(6) = conv_func(0.5 * (_x[6]+_x[4]), 0.5 * (_y[6]+_y[4]), 0.5 * (_z[6]+_z[4]), t)[1];
	Vf(7) = conv_func(0.5 * (_x[7]+_x[5]), 0.5 * (_y[7]+_y[5]), 0.5 * (_z[7]+_z[5]), t)[1];
	
	Vf(8) = conv_func(0.5 * (_x[4]+_x[0]), 0.5 * (_y[4]+_y[0]), 0.5 * (_z[4]+_z[0]), t)[2];
	Vf(9) = conv_func(0.5 * (_x[5]+_x[1]), 0.5 * (_y[5]+_y[1]), 0.5 * (_z[5]+_z[1]), t)[2];
	Vf(10) = conv_func(0.5 * (_x[6]+_x[2]), 0.5 * (_y[6]+_y[2]), 0.5 * (_z[6]+_z[2]), t)[2];
	Vf(11) = conv_func(0.5 * (_x[7]+_x[3]), 0.5 * (_y[7]+_y[3]), 0.5 * (_z[7]+_z[3]), t)[2];

	Vector b = V * Vf;
	return b;
	//for (int i(0); i < _local_matrix_size; ++i) {
	//
	//
	//	auto f = Function::TestFf(_x, _y, _z);
	//	V(i) = _integ->Integrate(BasisFunction::getAt(i) * (J::GetValueAtInverseNoDet(0, i / 4) * f[0] +
	//														J::GetValueAtInverseNoDet(1, i / 4) * f[1] +
	//														J::GetValueAtInverseNoDet(2, i / 4) * f[2]));
	//}

}

auto 
operator*(std::function<double_t(double_t, double_t, double_t)> f1, std::function<double_t(double_t, double_t, double_t)> f2) 
	   -> std::function<double_t(double_t, double_t, double_t)> {
	return [f1, f2](double_t t0, double_t t1, double_t t2) { return f1(t0, t1, t2) * f2(t0, t1, t2); };
}

auto 
operator+(std::function<double_t(double_t, double_t, double_t)> f1, std::function<double_t(double_t, double_t, double_t)> f2) 
	   -> std::function<double_t(double_t, double_t, double_t)> {
	return [f1, f2](double_t t0, double_t t1, double_t t2) { return f1(t0, t1, t2) + f2(t0, t1, t2); };
}

auto 
operator/(std::function<double_t(double_t, double_t, double_t)> f1, std::function<double_t(double_t, double_t, double_t)> f2) 
	   -> std::function<double_t(double_t, double_t, double_t)> {
	return [f1, f2](double_t t0, double_t t1, double_t t2) { return f1(t0, t1, t2) / f2(t0, t1, t2); };
}

auto 
operator/(double_t c, std::function<double_t(double_t, double_t, double_t)> f) 
	   -> std::function<double_t(double_t, double_t, double_t)> {
	return [c, f](double_t t0, double_t t1, double_t t2) { return c / f(t0, t1, t2); };
}
