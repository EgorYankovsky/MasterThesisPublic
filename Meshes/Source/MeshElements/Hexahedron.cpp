#include "pch.h"
#include "Include/MeshElements/Hexahedron.h"

//#define PARALLEL
#define SEQUENTIAL
#define BENCH

#include "Include/CoordinatesConverter.h"

void 
MeshElements::Hexahedron::declare_locals(const std::vector<std::shared_ptr<IPoint>>& points
									   , std::array<double, 8>& x
									   , std::array<double, 8>& y
									   , std::array<double, 8>& z) {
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

	std::array<double, 8> _x = {};
	std::array<double, 8> _y = {};
	std::array<double, 8> _z = {};

	declare_locals(points, _x, _y, _z);
	J J(_x, _y, _z);

	if (J.is_diagonal()) { // Parallelepiped logic.
		double hx = _x[7] - _x[0]; double hy = _y[7] - _y[0]; double hz = _z[7] - _z[0];

		double c = 2.0 / (3.0 * hx * hy * hz);

		for (size_t i(0); i < 12; ++i)
			for (size_t j(0); j < 12; ++j) {
				
				if (i / 4 == 0 && j / 4 == 0) {
					M(i, j) = c * hy * hy * G1[i % 4][j % 4] + c * hz * hz * G2[i % 4][j % 4];
					continue;
				}
				
				else if (i / 4 == 1 && j / 4 == 1) {
					M(i, j) = c * hx * hx * G1[i % 4][j % 4] + c * hz * hz * G2[i % 4][j % 4];
					continue;
				}
				
				else if (i / 4 == 2 && j / 4 == 2) {
					M(i, j) = c * hx * hx * G1[i % 4][j % 4] + c * hy * hy * G2[i % 4][j % 4];
					continue;
				}
				
				else if ((i / 4 == 1 && j / 4 == 0) || (i / 4 == 0 && j / 4 == 1)) {
					M(i, j) = -1.0 * c * hz * hz * G2[i % 4][j % 4];
					continue;
				}
				
				else if ((i / 4 == 2 && j / 4 == 1) || (i / 4 == 1 && j / 4 == 2)) {
					M(i, j) = -1.0 * c * hx * hx * G1[i % 4][j % 4];
					continue;
				}
				
				else if (i / 4 == 0 && j / 4 == 2) {
					M(i, j) = c * hy * hy * G3[i % 4][j % 4];
					continue;
				}
				
				else if (i / 4 == 2 && j / 4 == 0) {
					M(i, j) = c * hy * hy * G3[j % 4][i % 4];
					continue;
				}
				else throw std::exception("Out of range in Hexahedron::generate_stiffness_matrix.");
			}
	}
	else {	// Default hexahedron logic.
		for (size_t i(0); i < _local_matrix_size; ++i) {
			for (size_t j(0); j < _local_matrix_size; ++j) {

				auto rotPhi_i = BasisFunction::get_rot_at(i);
				auto rotPhi_j = BasisFunction::get_rot_at(j);

				std::array<std::function<double(double, double, double)>, 3> v1{
					J(0, 0) * rotPhi_i[0] + J(1, 0) * rotPhi_i[1] + J(2, 0) * rotPhi_i[2],
					J(0, 1) * rotPhi_i[0] + J(1, 1) * rotPhi_i[1] + J(2, 1) * rotPhi_i[2],
					J(0, 2) * rotPhi_i[0] + J(1, 2) * rotPhi_i[1] + J(2, 2) * rotPhi_i[2],
				};

				std::array<std::function<double(double, double, double)>, 3> v2{
					J(0, 0) * rotPhi_j[0] + J(1, 0) * rotPhi_j[1] + J(2, 0) * rotPhi_j[2],
					J(0, 1) * rotPhi_j[0] + J(1, 1) * rotPhi_j[1] + J(2, 1) * rotPhi_j[2],
					J(0, 2) * rotPhi_j[0] + J(1, 2) * rotPhi_j[1] + J(2, 2) * rotPhi_j[2],
				};

				M(i, j) = _integ->Integrate((v1[0] * v2[0] + v1[1] * v2[1] + v1[2] * v2[2]) / J.det());
			}
		}
	}
	return M;
}

auto 
MeshElements::Hexahedron::generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	DenseMatrix M(12);

	std::array<double, 8> _x = {};
	std::array<double, 8> _y = {};
	std::array<double, 8> _z = {};

	declare_locals(points, _x, _y, _z);
	J J(_x, _y, _z);

	if (J.is_diagonal()) { // Parallelepiped logic.
		double hx = _x[7] - _x[0]; double hy = _y[7] - _y[0]; double hz = _z[7] - _z[0];
		double c = (hx * hy * hz) / 9.0;

		for (size_t i(0); i < 12; ++i)
			for (size_t j(0); j < 12; ++j) {
				if (i / 4 == j / 4) {
					if (i / 4 == 0)		 M(i, j) = c / (hx * hx) * D[i % 4][j % 4];
					else if (i / 4 == 1) M(i, j) = c / (hy * hy) * D[i % 4][j % 4];
					else if (i / 4 == 2) M(i, j) = c / (hz * hz) * D[i % 4][j % 4];
				}
				else M(i, j) = 0.0;
			}
	}
	else {	// Hexahedron logic.
		for (size_t i(0); i < _local_matrix_size; ++i) {
			for (size_t j(0); j < _local_matrix_size; ++j) {
				M(i, j) = _integ->Integrate((BasisFunction::getAt(i) * BasisFunction::getAt(j) *
					(J.get_at_inverse_no_det(0, i / 4) * J.get_at_inverse_no_det(0, j / 4) +
						J.get_at_inverse_no_det(1, i / 4) * J.get_at_inverse_no_det(1, j / 4) +
						J.get_at_inverse_no_det(2, i / 4) * J.get_at_inverse_no_det(2, j / 4))) / J.det());
			}
		}
	}
	return M;
}

auto 
MeshElements::Hexahedron::generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	throw std::exception("Hexahedron::generate_potential_matrix not implemented.");
}

auto 
MeshElements::Hexahedron::generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	DenseMatrix M(12);

	std::array<double, 8> _x = {};
	std::array<double, 8> _y = {};
	std::array<double, 8> _z = {};

	declare_locals(points, _x, _y, _z);
	//J::SetValues(_x, _y, _z);
	J J(_x, _y, _z);
	if (J.is_diagonal()) {
		double hx = _x[7] - _x[0]; double hy = _y[7] - _y[0]; double hz = _z[7] - _z[0];
		double c = (hx * hy * hz) / 9.0;

		for (size_t i(0); i < 12; ++i)
			for (size_t j(0); j < 12; ++j) {
				if (i / 4 == j / 4) {
					if (i / 4 == 0)		 M(i, j) = c / (hx * hx) * D[i % 4][j % 4];
					else if (i / 4 == 1) M(i, j) = c / (hy * hy) * D[i % 4][j % 4];
					else if (i / 4 == 2) M(i, j) = c / (hz * hz) * D[i % 4][j % 4];
				}
				else M(i, j) = 0.0;
			}
	}
	else {
		for (size_t i(0); i < _local_matrix_size; ++i) {
			for (size_t j(0); j < _local_matrix_size; ++j) {

				M(i, j) = _integ->Integrate((BasisFunction::getAt(i) * BasisFunction::getAt(j) *
					(J.get_at_inverse_no_det(0, i / 4) * J.get_at_inverse_no_det(0, j / 4) +
						J.get_at_inverse_no_det(1, i / 4) * J.get_at_inverse_no_det(1, j / 4) +
						J.get_at_inverse_no_det(2, i / 4) * J.get_at_inverse_no_det(2, j / 4))) / J.det());


				//M(i, j) = _integ->Integrate(BasisFunction::getAt(i) * BasisFunction::getAt(j) * f);
				//_values[i][j] = _koef * Integration::Gauss3(J::GetDeterminant() * BasisFunction::getAt(i) * 
				//																  BasisFunction::getAt(j) * f);
			}
		}
	}
	return M;
}

auto 
MeshElements::Hexahedron::generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
										, double t
										, std::variant<function2D, function3D> f) -> Vector {
	Vector V(12);
	Vector Vf(12);


	std::array<double, 8> _x = {};
	std::array<double, 8> _y = {};
	std::array<double, 8> _z = {};
	auto d_start = std::chrono::high_resolution_clock::now();
	declare_locals(points, _x, _y, _z);
	J J(_x, _y, _z);
	auto d_end = std::chrono::high_resolution_clock::now();
	decltype(auto) conv_func = std::get<function3D>(f);
	auto c_start = std::chrono::high_resolution_clock::now();
	auto C = generate_C_matrix(points);
	auto c_end = std::chrono::high_resolution_clock::now();
	
	
	std::array<vector3D, 12> diffVec = { {
	{ _x[1] - _x[0], _y[1] - _y[0], _z[1] - _z[0]},
	{ _x[3] - _x[2], _y[3] - _y[2], _z[3] - _z[2]},
	{ _x[5] - _x[4], _y[5] - _y[4], _z[5] - _z[4]},
	{ _x[7] - _x[6], _y[7] - _y[6], _z[7] - _z[6]},
	
	{ _x[2] - _x[0], _y[2] - _y[0], _z[2] - _z[0]},
	{ _x[3] - _x[1], _y[3] - _y[1], _z[3] - _z[1]},
	{ _x[6] - _x[4], _y[6] - _y[4], _z[6] - _z[4]},
	{ _x[7] - _x[5], _y[7] - _y[5], _z[7] - _z[5]},
	
	{ _x[4] - _x[0], _y[4] - _y[0], _z[4] - _z[0]},
	{ _x[5] - _x[1], _y[5] - _y[1], _z[5] - _z[1]},
	{ _x[6] - _x[2], _y[6] - _y[2], _z[6] - _z[2]},
	{ _x[7] - _x[3], _y[7] - _y[3], _z[7] - _z[3]},
	} };
	/*
	std::vector<double> ls = {
		sqrt(diffVec[0][0] * diffVec[0][0] + diffVec[0][1] * diffVec[0][1] + diffVec[0][2] * diffVec[0][2]),
		sqrt(diffVec[1][0] * diffVec[1][0] + diffVec[1][1] * diffVec[1][1] + diffVec[1][2] * diffVec[1][2]),
		sqrt(diffVec[2][0] * diffVec[2][0] + diffVec[2][1] * diffVec[2][1] + diffVec[2][2] * diffVec[2][2]),
		sqrt(diffVec[3][0] * diffVec[3][0] + diffVec[3][1] * diffVec[3][1] + diffVec[3][2] * diffVec[3][2]),

		sqrt(diffVec[4][0] * diffVec[4][0] + diffVec[4][1] * diffVec[4][1] + diffVec[4][2] * diffVec[4][2]),
		sqrt(diffVec[5][0] * diffVec[5][0] + diffVec[5][1] * diffVec[5][1] + diffVec[5][2] * diffVec[5][2]),
		sqrt(diffVec[6][0] * diffVec[6][0] + diffVec[6][1] * diffVec[6][1] + diffVec[6][2] * diffVec[6][2]),
		sqrt(diffVec[7][0] * diffVec[7][0] + diffVec[7][1] * diffVec[7][1] + diffVec[7][2] * diffVec[7][2]),
		
		sqrt(diffVec[8][0] * diffVec[8][0] + diffVec[8][1] * diffVec[8][1] + diffVec[8][2] * diffVec[8][2]),
		sqrt(diffVec[9][0] * diffVec[9][0] + diffVec[9][1] * diffVec[9][1] + diffVec[9][2] * diffVec[9][2]),
		sqrt(diffVec[10][0] * diffVec[10][0] + diffVec[10][1] * diffVec[10][1] + diffVec[10][2] * diffVec[10][2]),
		sqrt(diffVec[11][0] * diffVec[11][0] + diffVec[11][1] * diffVec[11][1] + diffVec[11][2] * diffVec[11][2]),
	};
	*/


	std::array<vector3D, 12> middles = { {
		{ 0.5 * (_x[1] + _x[0]), 0.5 * (_y[1] + _y[0]), 0.5 * (_z[1] + _z[0])},
		{ 0.5 * (_x[3] + _x[2]), 0.5 * (_y[3] + _y[2]), 0.5 * (_z[3] + _z[2])},
		{ 0.5 * (_x[5] + _x[4]), 0.5 * (_y[5] + _y[4]), 0.5 * (_z[5] + _z[4])},
		{ 0.5 * (_x[7] + _x[6]), 0.5 * (_y[7] + _y[6]), 0.5 * (_z[7] + _z[6])},
	
		{ 0.5 * (_x[2] + _x[0]), 0.5 * (_y[2] + _y[0]), 0.5 * (_z[2] + _z[0])},
		{ 0.5 * (_x[3] + _x[1]), 0.5 * (_y[3] + _y[1]), 0.5 * (_z[3] + _z[1])},
		{ 0.5 * (_x[6] + _x[4]), 0.5 * (_y[6] + _y[4]), 0.5 * (_z[6] + _z[4])},
		{ 0.5 * (_x[7] + _x[5]), 0.5 * (_y[7] + _y[5]), 0.5 * (_z[7] + _z[5])},
	
		{ 0.5 * (_x[4] + _x[0]), 0.5 * (_y[4] + _y[0]), 0.5 * (_z[4] + _z[0])},
		{ 0.5 * (_x[5] + _x[1]), 0.5 * (_y[5] + _y[1]), 0.5 * (_z[5] + _z[1])},
		{ 0.5 * (_x[6] + _x[2]), 0.5 * (_y[6] + _y[2]), 0.5 * (_z[6] + _z[2])},
		{ 0.5 * (_x[7] + _x[3]), 0.5 * (_y[7] + _y[3]), 0.5 * (_z[7] + _z[3])},
	} };

	std::array<std::array<std::function<double(double, double, double)>, 3>, 3> Jt =
	{
		{
			{
				J.get_at_transposed(0,0), J.get_at_transposed(0,1), J.get_at_transposed(0,2),
			},
			{
				J.get_at_transposed(1,0), J.get_at_transposed(1,1), J.get_at_transposed(1,2),
			},
			{
				J.get_at_transposed(2,0), J.get_at_transposed(2,1), J.get_at_transposed(2,2),
			}
		}
	};

	std::array<std::array<std::function<double(double, double, double)>, 3>, 3> J_1 =
	{
		{
			{
				J.get_at_inverse(0,0), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(0,1), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(0,2), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
			},
			{
				J.get_at_inverse(1,0), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(1,1), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(1,2), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
			},
			{
				J.get_at_inverse(2,0), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(2,1), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(2,2), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
			}
		}
	};


#ifndef PARALLEL
	for (size_t i(0); i < 12; ++i) {
		auto gen_f_start = std::chrono::high_resolution_clock::now();

		auto eps = lv[i][0];
		auto eta = lv[i][1];
		auto zeta = lv[i][2];

		//double l = ls[i];
		double l = sqrt(diffVec[i][0] * diffVec[i][0] + 
						diffVec[i][1] * diffVec[i][1] + 
						diffVec[i][2] * diffVec[i][2]);

		vector3D tau{
				Jt[0][0](eps, eta, zeta) * w[i][0] + Jt[0][1](eps, eta, zeta) * w[i][1] + Jt[0][2](eps, eta, zeta) * w[i][2],
				Jt[1][0](eps, eta, zeta) * w[i][0] + Jt[1][1](eps, eta, zeta) * w[i][1] + Jt[1][2](eps, eta, zeta) * w[i][2],
				Jt[2][0](eps, eta, zeta) * w[i][0] + Jt[2][1](eps, eta, zeta) * w[i][1] + Jt[2][2](eps, eta, zeta) * w[i][2]
		};

		tau[0] *= 2.0 / l; tau[1] *= 2.0 / l; tau[2] *= 2.0 / l;
		
		
		auto f_start = std::chrono::high_resolution_clock::now();

		decltype(auto) F = conv_func(middles[i][0], middles[i][1], middles[i][2], t);	// !!!!

		auto f_end = std::chrono::high_resolution_clock::now();
		auto gen_f_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(f_end - f_start).count();

		std::cout << "declaration time: **" << gen_f_elapsed << "** s\n";

		
		double a = F[0] * tau[0] + F[1] * tau[1] + F[2] * tau[2];
		std::array<double, 3> b1 = {
			J_1[0][0](eps, eta, zeta) * w[i][0] + J_1[0][1](eps, eta, zeta) * w[i][1] + J_1[0][2](eps, eta, zeta) * w[i][2],
			J_1[1][0](eps, eta, zeta) * w[i][0] + J_1[1][1](eps, eta, zeta) * w[i][1] + J_1[1][2](eps, eta, zeta) * w[i][2],
			J_1[2][0](eps, eta, zeta) * w[i][0] + J_1[2][1](eps, eta, zeta) * w[i][1] + J_1[2][2](eps, eta, zeta) * w[i][2]
		};
		double b = b1[0] * tau[0] + b1[1] * tau[1] + b1[2] * tau[2];
		Vf(i) = a / b;
		auto gen_f_end = std::chrono::high_resolution_clock::now();
		auto gen_gen_f_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(f_end - f_start).count();

		std::cout << "total generat time: **" << gen_gen_f_elapsed << "** s\n";

	}
#endif

#ifdef PARALLEL
	std::array<double, 12> global_buffer{};

#pragma omp parallel
	{
		std::array<double, 12> local_buffer{};
#pragma omp for
		for (size_t i(0); i < 12; ++i) {

			auto eps = lv[i][0];
			auto eta = lv[i][1];
			auto zeta = lv[i][2];

			double l = sqrt(diffVec[i][0] * diffVec[i][0] +
							diffVec[i][1] * diffVec[i][1] +
							diffVec[i][2] * diffVec[i][2]);
			/*
			std::array<std::array<double, 3>, 3> Jt =
			{
				{
					{
						J.get_at_transposed(0,0)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_transposed(0,1)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_transposed(0,2)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
					},
					{
						J.get_at_transposed(1,0)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_transposed(1,1)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_transposed(1,2)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
					},
					{
						J.get_at_transposed(2,0)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_transposed(2,1)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_transposed(2,2)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
					}
				}
			};

			std::array<std::array<double, 3>, 3> J_1 =
			{
				{
					{
						J.get_at_inverse(0,0)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_inverse(0,1)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_inverse(0,2)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
					},
					{
						J.get_at_inverse(1,0)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_inverse(1,1)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_inverse(1,2)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
					},
					{
						J.get_at_inverse(2,0)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_inverse(2,1)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
						J.get_at_inverse(2,2)(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
					}
				}
			};
			*/

			vector3D tau{
					Jt[0][0](eps, eta, zeta) * w[i][0] + Jt[0][1](eps, eta, zeta) * w[i][1] + Jt[0][2](eps, eta, zeta) * w[i][2],
					Jt[1][0](eps, eta, zeta) * w[i][0] + Jt[1][1](eps, eta, zeta) * w[i][1] + Jt[1][2](eps, eta, zeta) * w[i][2],
					Jt[2][0](eps, eta, zeta) * w[i][0] + Jt[2][1](eps, eta, zeta) * w[i][1] + Jt[2][2](eps, eta, zeta) * w[i][2]
			};

			tau[0] *= 2.0 / l; tau[1] *= 2.0 / l; tau[2] *= 2.0 / l;
			decltype(auto) F = conv_func(middles[i][0], middles[i][1], middles[i][2], t);
			double a = F[0] * tau[0] + F[1] * tau[1] + F[2] * tau[2];
			std::array<double, 3> b1 = {
				J_1[0][0](eps, eta, zeta) * w[i][0] + J_1[0][1](eps, eta, zeta) * w[i][1] + J_1[0][2](eps, eta, zeta) * w[i][2],
				J_1[1][0](eps, eta, zeta) * w[i][0] + J_1[1][1](eps, eta, zeta) * w[i][1] + J_1[1][2](eps, eta, zeta) * w[i][2],
				J_1[2][0](eps, eta, zeta) * w[i][0] + J_1[2][1](eps, eta, zeta) * w[i][1] + J_1[2][2](eps, eta, zeta) * w[i][2]
			};
			double b = b1[0] * tau[0] + b1[1] * tau[1] + b1[2] * tau[2];
			local_buffer[i] = a / b;
		}


#pragma omp critical
		{
			for (size_t i(0); i < global_buffer.size(); ++i)
				global_buffer[i] = local_buffer[i];
		}
	}
	for (size_t i(0); i < global_buffer.size(); ++i)
		Vf(i) = global_buffer[i];
#endif

	auto v_end = std::chrono::high_resolution_clock::now();
	auto declr_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(d_end - d_start).count();
	auto gen_c_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(c_end - c_start).count();
	auto gen_v_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(v_end - c_end).count();
	
	std::cout << "declaration time: **" << declr_elapsed << "** s\n";
	std::cout << "Generation C time: **" << gen_c_elapsed << "** s\n";
	std::cout << "Generation V time: **" << gen_v_elapsed << "** s\n";

	Vector b = C * Vf;
	return b;
}

auto MeshElements::Hexahedron::generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
											 , double t
											 , std::shared_ptr<IEquationRightSide> rs) -> Vector {
	Vector V(12);
	Vector Vf(12);


	std::array<double, 8> _x = {};
	std::array<double, 8> _y = {};
	std::array<double, 8> _z = {};
	//auto d_start = std::chrono::high_resolution_clock::now();
	declare_locals(points, _x, _y, _z);
	J J(_x, _y, _z);
	//auto d_end = std::chrono::high_resolution_clock::now();
	//auto c_start = std::chrono::high_resolution_clock::now();
	auto C = generate_C_matrix(points);
	//auto c_end = std::chrono::high_resolution_clock::now();


	std::array<vector3D, 12> diffVec = { {
	{ _x[1] - _x[0], _y[1] - _y[0], _z[1] - _z[0]},
	{ _x[3] - _x[2], _y[3] - _y[2], _z[3] - _z[2]},
	{ _x[5] - _x[4], _y[5] - _y[4], _z[5] - _z[4]},
	{ _x[7] - _x[6], _y[7] - _y[6], _z[7] - _z[6]},

	{ _x[2] - _x[0], _y[2] - _y[0], _z[2] - _z[0]},
	{ _x[3] - _x[1], _y[3] - _y[1], _z[3] - _z[1]},
	{ _x[6] - _x[4], _y[6] - _y[4], _z[6] - _z[4]},
	{ _x[7] - _x[5], _y[7] - _y[5], _z[7] - _z[5]},

	{ _x[4] - _x[0], _y[4] - _y[0], _z[4] - _z[0]},
	{ _x[5] - _x[1], _y[5] - _y[1], _z[5] - _z[1]},
	{ _x[6] - _x[2], _y[6] - _y[2], _z[6] - _z[2]},
	{ _x[7] - _x[3], _y[7] - _y[3], _z[7] - _z[3]},
	} };
	/*
	std::vector<double> ls = {
		sqrt(diffVec[0][0] * diffVec[0][0] + diffVec[0][1] * diffVec[0][1] + diffVec[0][2] * diffVec[0][2]),
		sqrt(diffVec[1][0] * diffVec[1][0] + diffVec[1][1] * diffVec[1][1] + diffVec[1][2] * diffVec[1][2]),
		sqrt(diffVec[2][0] * diffVec[2][0] + diffVec[2][1] * diffVec[2][1] + diffVec[2][2] * diffVec[2][2]),
		sqrt(diffVec[3][0] * diffVec[3][0] + diffVec[3][1] * diffVec[3][1] + diffVec[3][2] * diffVec[3][2]),

		sqrt(diffVec[4][0] * diffVec[4][0] + diffVec[4][1] * diffVec[4][1] + diffVec[4][2] * diffVec[4][2]),
		sqrt(diffVec[5][0] * diffVec[5][0] + diffVec[5][1] * diffVec[5][1] + diffVec[5][2] * diffVec[5][2]),
		sqrt(diffVec[6][0] * diffVec[6][0] + diffVec[6][1] * diffVec[6][1] + diffVec[6][2] * diffVec[6][2]),
		sqrt(diffVec[7][0] * diffVec[7][0] + diffVec[7][1] * diffVec[7][1] + diffVec[7][2] * diffVec[7][2]),

		sqrt(diffVec[8][0] * diffVec[8][0] + diffVec[8][1] * diffVec[8][1] + diffVec[8][2] * diffVec[8][2]),
		sqrt(diffVec[9][0] * diffVec[9][0] + diffVec[9][1] * diffVec[9][1] + diffVec[9][2] * diffVec[9][2]),
		sqrt(diffVec[10][0] * diffVec[10][0] + diffVec[10][1] * diffVec[10][1] + diffVec[10][2] * diffVec[10][2]),
		sqrt(diffVec[11][0] * diffVec[11][0] + diffVec[11][1] * diffVec[11][1] + diffVec[11][2] * diffVec[11][2]),
	};
	*/


	std::array<vector3D, 12> middles = { {
		{ 0.5 * (_x[1] + _x[0]), 0.5 * (_y[1] + _y[0]), 0.5 * (_z[1] + _z[0])},
		{ 0.5 * (_x[3] + _x[2]), 0.5 * (_y[3] + _y[2]), 0.5 * (_z[3] + _z[2])},
		{ 0.5 * (_x[5] + _x[4]), 0.5 * (_y[5] + _y[4]), 0.5 * (_z[5] + _z[4])},
		{ 0.5 * (_x[7] + _x[6]), 0.5 * (_y[7] + _y[6]), 0.5 * (_z[7] + _z[6])},

		{ 0.5 * (_x[2] + _x[0]), 0.5 * (_y[2] + _y[0]), 0.5 * (_z[2] + _z[0])},
		{ 0.5 * (_x[3] + _x[1]), 0.5 * (_y[3] + _y[1]), 0.5 * (_z[3] + _z[1])},
		{ 0.5 * (_x[6] + _x[4]), 0.5 * (_y[6] + _y[4]), 0.5 * (_z[6] + _z[4])},
		{ 0.5 * (_x[7] + _x[5]), 0.5 * (_y[7] + _y[5]), 0.5 * (_z[7] + _z[5])},

		{ 0.5 * (_x[4] + _x[0]), 0.5 * (_y[4] + _y[0]), 0.5 * (_z[4] + _z[0])},
		{ 0.5 * (_x[5] + _x[1]), 0.5 * (_y[5] + _y[1]), 0.5 * (_z[5] + _z[1])},
		{ 0.5 * (_x[6] + _x[2]), 0.5 * (_y[6] + _y[2]), 0.5 * (_z[6] + _z[2])},
		{ 0.5 * (_x[7] + _x[3]), 0.5 * (_y[7] + _y[3]), 0.5 * (_z[7] + _z[3])},
	} };

	std::array<std::array<std::function<double(double, double, double)>, 3>, 3> Jt =
	{
		{
			{
				J.get_at_transposed(0,0), J.get_at_transposed(0,1), J.get_at_transposed(0,2),
			},
			{
				J.get_at_transposed(1,0), J.get_at_transposed(1,1), J.get_at_transposed(1,2),
			},
			{
				J.get_at_transposed(2,0), J.get_at_transposed(2,1), J.get_at_transposed(2,2),
			}
		}
	};

	std::array<std::array<std::function<double(double, double, double)>, 3>, 3> J_1 =
	{
		{
			{
				J.get_at_inverse(0,0), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(0,1), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(0,2), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
			},
			{
				J.get_at_inverse(1,0), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(1,1), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(1,2), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
			},
			{
				J.get_at_inverse(2,0), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(2,1), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
				J.get_at_inverse(2,2), //(local_vars[i][0], local_vars[i][1], local_vars[i][2]),
			}
		}
	};

	for (size_t i(0); i < 12; ++i) {
		auto gen_f_start = std::chrono::high_resolution_clock::now();

		auto eps = lv[i][0];
		auto eta = lv[i][1];
		auto zeta = lv[i][2];

		//double l = ls[i];
		double l = sqrt(diffVec[i][0] * diffVec[i][0] +
			diffVec[i][1] * diffVec[i][1] +
			diffVec[i][2] * diffVec[i][2]);

		vector3D tau{
				Jt[0][0](eps, eta, zeta) * w[i][0] + Jt[0][1](eps, eta, zeta) * w[i][1] + Jt[0][2](eps, eta, zeta) * w[i][2],
				Jt[1][0](eps, eta, zeta) * w[i][0] + Jt[1][1](eps, eta, zeta) * w[i][1] + Jt[1][2](eps, eta, zeta) * w[i][2],
				Jt[2][0](eps, eta, zeta) * w[i][0] + Jt[2][1](eps, eta, zeta) * w[i][1] + Jt[2][2](eps, eta, zeta) * w[i][2]
		};

		tau[0] *= 2.0 / l; tau[1] *= 2.0 / l; tau[2] *= 2.0 / l;


		//auto f_start = std::chrono::high_resolution_clock::now();

		decltype(auto) F = rs->count(middles[i][0], middles[i][1], middles[i][2], t);	// !!!!

		//auto f_end = std::chrono::high_resolution_clock::now();
		//auto gen_f_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(f_end - f_start).count();

		//std::cout << "declaration time: **" << gen_f_elapsed << "** s\n";


		double a = F[0] * tau[0] + F[1] * tau[1] + F[2] * tau[2];
		std::array<double, 3> b1 = {
			J_1[0][0](eps, eta, zeta) * w[i][0] + J_1[0][1](eps, eta, zeta) * w[i][1] + J_1[0][2](eps, eta, zeta) * w[i][2],
			J_1[1][0](eps, eta, zeta) * w[i][0] + J_1[1][1](eps, eta, zeta) * w[i][1] + J_1[1][2](eps, eta, zeta) * w[i][2],
			J_1[2][0](eps, eta, zeta) * w[i][0] + J_1[2][1](eps, eta, zeta) * w[i][1] + J_1[2][2](eps, eta, zeta) * w[i][2]
		};
		double b = b1[0] * tau[0] + b1[1] * tau[1] + b1[2] * tau[2];
		
		//if (isnan(a)) {
		//	decltype(auto) F1 = rs->count(middles[i][0], middles[i][1], middles[i][2], t);	// !!!!
		//	std::cout << F[0] << " " << F[1] << " " << F[2] << std::endl;
		//	std::cout << tau[0] << " " << tau[1] << " " << tau[2] << std::endl;
		//}
		
		//if (isnan(b)) {
		//	std::cout << b1[0] << " " << b1[1] << " " << b1[2] << std::endl;
		//	std::cout << tau[0] << " " << tau[1] << " " << tau[2] << std::endl;
		//}
		
		Vf(i) = a / b;

		


		//auto gen_f_end = std::chrono::high_resolution_clock::now();
		//auto gen_gen_f_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(f_end - f_start).count();

		//std::cout << "total generat time: **" << gen_gen_f_elapsed << "** s\n";

	}

	//auto v_end = std::chrono::high_resolution_clock::now();
	//auto declr_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(d_end - d_start).count();
	//auto gen_c_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(c_end - c_start).count();
	//auto gen_v_elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(v_end - c_end).count();

	//std::cout << "declaration time: **" << declr_elapsed << "** s\n";
	//std::cout << "Generation C time: **" << gen_c_elapsed << "** s\n";
	//std::cout << "Generation V time: **" << gen_v_elapsed << "** s\n";

	Vector vb = C * Vf;

	//for (size_t ind(0); ind < vb.get_size(); ++ind)
	//	if (isnan(vb(ind)))
	//		std::cout << ind << std::endl;

	return vb;
}

auto 
MeshElements::Hexahedron::count_vector(const std::vector<double>& q
									 , const std::vector<std::shared_ptr<IPoint>>& points
									 , std::shared_ptr<IPoint> point) -> std::array<double, 3> {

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



	decltype(auto) p = std::dynamic_pointer_cast<PointXYZ>(point);
	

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
	J J(_x, _y, _z);
	decltype(auto) locals = coordinates_converter::convert_from_xyz(p->x,
																	p->y,
																	p->z,
																	_x, _y, _z);

	
	double eps = locals[0];
	double eta = locals[1];
	double zeta = locals[2];

	std::array<std::array<double, 3>, 3> J_1 =
	{
		{
			{
				J.get_at_inverse(0,0)(eps, eta, zeta),
				J.get_at_inverse(0,1)(eps, eta, zeta),
				J.get_at_inverse(0,2)(eps, eta, zeta),
			},
			{
				J.get_at_inverse(1,0)(eps, eta, zeta),
				J.get_at_inverse(1,1)(eps, eta, zeta),
				J.get_at_inverse(1,2)(eps, eta, zeta),
			},
			{
				J.get_at_inverse(2,0)(eps, eta, zeta),
				J.get_at_inverse(2,1)(eps, eta, zeta),
				J.get_at_inverse(2,2)(eps, eta, zeta),
			}
		}
	};
	vector ans{ 0.0, 0.0, 0.0 };
	for (int i = 0; i < 12; ++i) {
		int index = i; switcher(index);
		decltype(auto) phi = vector{ BasisFunction::get_at(i)[0](eps, eta, zeta),
									 BasisFunction::get_at(i)[1](eps, eta, zeta),
									 BasisFunction::get_at(i)[2](eps, eta, zeta) };
		decltype(auto) psiVector = mv_multiplication(J_1, phi);
		decltype(auto) q_i = q[index];
		ans[0] += q_i * psiVector[0]; ans[1] += q_i * psiVector[1]; ans[2] += q_i * psiVector[2];
	}
	return ans;
}

auto 
operator*(std::function<double(double, double, double)> f1, std::function<double(double, double, double)> f2) 
	   -> std::function<double(double, double, double)> {
	return [f1, f2](double t0, double t1, double t2) { return f1(t0, t1, t2) * f2(t0, t1, t2); };
}

auto 
operator+(std::function<double(double, double, double)> f1, std::function<double(double, double, double)> f2) 
	   -> std::function<double(double, double, double)> {
	return [f1, f2](double t0, double t1, double t2) { return f1(t0, t1, t2) + f2(t0, t1, t2); };
}

auto 
operator/(std::function<double(double, double, double)> f1, std::function<double(double, double, double)> f2) 
	   -> std::function<double(double, double, double)> {
	return [f1, f2](double t0, double t1, double t2) { return f1(t0, t1, t2) / f2(t0, t1, t2); };
}

auto 
operator/(double c, std::function<double(double, double, double)> f) 
	   -> std::function<double(double, double, double)> {
	return [c, f](double t0, double t1, double t2) { return c / f(t0, t1, t2); };
}
