#pragma once

#include <string>
#include <vector>
#include <array>
#include <memory>
#include <random>
#include <limits>

#include <TasksHeader.h>
#include <FiniteMethods.h>
#include <Solvers.h>
#include <MeshHeader.h>
#include <LoggersHeader.h>
#include <MathematicalObjects.h>

// [0] ->
//		[0] => r0
//		[1] => rn
//		[2] => z0
//		[3] => zn
// [1] ->
//		[0] => mu
//		[1] => gamma
//		[2] => sigma
using field2D = std::pair<std::array<size_t, 4>, std::array<double_t, 3>>;

// Scalar function f(r, z, t) => const.
using function2D = std::function<double_t(double_t, double_t, double_t)>;

namespace Tests {
	const std::string _test_output_path = "..\\Data\\Output\\EquationTests\\";

#pragma region ScalarTests

	template <typename T>
	void print_template_line(std::ostream& stream_out,
							 const T& column1, const T& column2, const T& column3
						   , const T& column4, const T& column5, const T& column6, const T& column7) {
		stream_out << "| " << std::scientific << std::setprecision(8) 
						   << std::setw(15) << column1 << " | "
						   << std::setw(15) << column2 << " | "
						   << std::setw(15) << column3 << " | "
						   << std::setw(15) << column4 << " | "
						   << std::setw(15) << column5 << " | "
						   << std::setw(15) << column6 << " | "
						   << std::setw(15) << column7 << " |" << std::endl;
	}
	
	/*
	\hline
  1 & -1.0755e+03 & -2.2975e+02 & 1.7449e+02 & -2.9750e+01 \\
  \hline
  2 & -1.0262e+03 & -2.4095e+02 & 4.9263e+01 & -1.1196e+01 \\
  \hline
  3 & -1.0078e+03 & -2.4556e+02 & 1.8485e+01 & -4.6125e+00 \\
  \hline
  4 & -9.9912e+02 & -2.4780e+02 & 8.6397e+00 & -2.2385e+00 \\
  \hline
  5 & -9.9503e+02 & -2.4888e+02 & 4.0910e+00 & -1.0801e+00 \\
  \hline
  6 & -9.9309e+02 & -2.4940e+02 & 1.9469e+00 & -5.1964e-01 \\
  \hline
  7 & -9.9216e+02 & -2.4965e+02 & 9.2713e-01 & -2.4975e-01 \\
  \hline
  8 & -9.9172e+02 & -2.4977e+02 & 4.3971e-01 & -1.1997e-01 \\
  \hline
  9 & -9.9151e+02 & -2.4982e+02 & 2.0628e-01 & -5.7640e-02 \\
  \hline
  10 & -9.9142e+02 & -2.4985e+02 & 9.4383e-02 & -2.7719e-02 \\
  \hline
  11 & -9.9138e+02 & -2.4987e+02 & 4.0732e-02 & -1.3362e-02 \\
  \hline
  12 & -9.9136e+02 & -2.4987e+02 & 1.4992e-02 & -6.4710e-03 \\
  \hline
  13 & -9.9136e+02 & -2.4987e+02 & 2.6477e-03 & -3.1644e-03 \\
  \hline */


	template <typename T>
	void print_latex_template_line(std::ostream& stream_out,
							 const T& column1, const T& column2, const T& column3
						   , const T& column4, const T& column5, const T& column6, const T& column7) {
		stream_out << std::fixed << std::setprecision(2)
				   << std::setw(15) << column1 << " & "
				   << std::setw(15) << column2 << " & "
				   << std::setw(15) << column3 << " & "
				   << std::scientific << std::setprecision(6) << std::setw(15) << column4 << " & "
				   << std::setw(15) << column5 << " & "
				   << std::setw(15) << column6 << " & "
				   << std::setw(15) << column7 << " \\\\" << std::endl << "\\hline" << std::endl;
	}

	template <typename T1, typename T2>
	void print_template_line1(std::ostream& stream_out
							, const T1& column1, const T2& column2, const T2& column3, const T2& column4) {
		stream_out << "| " << std::scientific << std::setprecision(3)
			<< std::setw(5) << column1 << " | "
			<< std::setw(15) << column2 << " | "
			<< std::setw(15) << column3 << " | "
			<< std::setw(15) << column4 << " |" << std::endl;
	}

	template <typename T1, typename T2>
	void print_latex_template_line1(std::ostream& stream_out
							, const T1& column1, const T2& column2, const T2& column3, const T2& column4) {
		stream_out << std::scientific << std::setprecision(6)
			<< std::setw(15) << column1 << " & "
			<< std::setw(15) << column2 << " & "
			<< std::setw(15) << column3 << " & "
			<< std::setw(15) << column4 << " \\\\" << std::endl << "\\hline" << std::endl;


	}

	auto scalar_test_buffer_generator(const double_t&, const double_t&, const size_t&,
									  const double_t&, const double_t&, const size_t&) -> std::shared_ptr<SimpleCylindrical2DBuffer>;

	auto time_buffer_generator(const double_t&, const double_t&, const size_t&) -> std::shared_ptr<TimeBuffer>;

	void generate_random_points(std::vector<std::shared_ptr<PointRZ>>&
							  , const size_t&
							  , const double_t&, const double_t&
							  , const double_t&, const double_t&);
	
	void generate_random_points(std::vector<std::shared_ptr<PointRZ>>&
							  , std::vector<double_t>&
							  , const size_t&
							  , const double_t&, const double_t&
							  , const double_t&, const double_t&
							  , const double_t&, const double_t&);


	// Elliptic tests.
	// Equation:
	// -1/r d/dr (r du/dr) - (d^2 u / dz^2) + u/r^2 = f

	void elliptic_test_engine(std::ostream&, const size_t&
							, const double_t&, const double_t&, size_t&
							, const double_t&, const double_t&, size_t& , const size_t&
							, std::shared_ptr<function2D>, std::shared_ptr<function2D>
							, std::shared_ptr<std::vector<function2D>>);
	
	void parabolic_test_engine(std::ostream&, const size_t&
							 , const double_t&, const double_t&, size_t&
							 , const double_t&, const double_t&, size_t& , const size_t&
							 , std::shared_ptr<function2D>, std::shared_ptr<function2D>
							 , std::shared_ptr<std::vector<function2D>>
							 , const double_t&, const double_t&, size_t&
							 , std::shared_ptr<function2D>);



	// U = 4.0; F = 4.0 / r^2
	void s_e_test_constant(const std::string& file_name = "ScalarEllipticalConstant.txt");

	// U = r; F = 0.0
	void s_e_test_linear_r(const std::string& file_name = "ScalarEllipticalLinearR.txt");
	// U = z; F = z / r^2
	void s_e_test_linear_z(const std::string& file_name = "ScalarEllipticalLinearZ.txt");
	// U = r+z; F = z / r^2 
	void s_e_test_linear_r_z(const std::string& file_name = "ScalarEllipticalLinearR_Z.txt");
	// U = r*z; F = 0.0
	void s_e_test_linear_rz(const std::string& file_name = "ScalarEllipticalLinearRZ.txt");
	
	// U = r^2; F = -3.0
	void s_e_test_quadric_r(const std::string& file_name = "ScalarEllipticalQuadricR.txt");
	// U = z^2; F = -2.0 + (z^2 / r^2)
	void s_e_test_quadric_z(const std::string& file_name = "ScalarEllipticalQuadricZ.txt");
	// U = r^2 + z^2; F = -5.0 + (z^2 / r^2)
	void s_e_test_quadric_r_z(const std::string& file_name = "ScalarEllipticalQuadricR_Z.txt");
	// U = (r + z)^2; F = -5.0 + (z^2 / r^2)
	void s_e_test_quadric_r_z_1(const std::string& file_name = "ScalarEllipticalQuadricR_Z_1.txt");
	// U = (rz)^2; F = -2.0*r^2 - 3.0*z^2
	void s_e_test_quadric_rz(const std::string& file_name = "ScalarEllipticalQuadricRZ.txt");
	
	// U = exp(r); F = -exp(r) / r^2 * (r^2 + r - 1)
	void s_e_test_exponential_r(const std::string& file_name = "ScalarEllipticalExponentialR.txt");
	// U = exp(z); F = -exp(z) / r^2 * (r^2 - 1)
	void s_e_test_exponential_z(const std::string& file_name = "ScalarEllipticalExponentialZ.txt");
	// U = exp(r) + exp(z); F = - (exp(r) / r^2 * (r^2 + r - 1) + exp(z) / r^2 * (r^2 - 1))
	void s_e_test_exponential_r_z(const std::string& file_name = "ScalarEllipticalExponentialR_Z.txt");
	// U = exp(r+z); F = -exp(r+z)/r^2 * (2r^2 + r - 1)
	void s_e_test_exponential_r_z_1(const std::string& file_name = "ScalarEllipticalExponentialR_Z_1.txt");
	// U = exp(rz); F = -exp(rz) / r^2 * (r^4 + (rz)^2 + rz - 1)
	void s_e_test_exponential_rz(const std::string& file_name = "ScalarEllipticalExponentialRZ.txt");

	// U = sin(r); F = -1/(r^2) * (r*cos(r) - r^2 * sin(r) - sin(r))
	void s_e_test_trigonometric_r(const std::string& file_name = "ScalarEllipticalTrigonometricR.txt");
	// U = sin(z); F = sin(z)/(r^2) * (r^2 + 1)
	void s_e_test_trigonometric_z(const std::string& file_name = "ScalarEllipticalTrigonometricZ.txt");
	// U = sin(rz); F = 1/r^2 * (-rz(cos(rz) - rz*sin(rz)) +r^4 *sin(rz) + sin(rz))
	void s_e_test_trigonometric_rz(const std::string& file_name = "ScalarEllipticalTrigonometricRZ.txt");


	// Parabolic tests.
	// Equation:
	// -1/r d/dr (r du/dr) - (d^2 u / dz^2) + u/r^2 + du/dt = f

	// U = 4; F = 4.0 / r^2
	void s_p_test_constant(const std::string& file_name = "ScalarParabolicConstant.txt");
	// U = t; F = t/r^2 + 1
	void s_p_test_linear_t(const std::string& file_name = "ScalarParabolicLinearT.txt");
	// U = r*t; F = r;
	void s_p_test_linear_rt(const std::string& file_name = "ScalarParabolicLinearRT.txt");
	// U = r*z*t; F = rz;
	void s_p_test_linear_rzt(const std::string& file_name = "ScalarParabolicLinearRZT.txt");

	// U = t^2; F = (t/r)^2 + 2t;
	void s_p_test_quadric_t(const std::string& file_name = "ScalarParabolicQuadricT.txt");
	// U = r*t^2; F = 2rt;
	void s_p_test_quadric_rt(const std::string& file_name = "ScalarParabolicQuadricRT.txt");
	// U = rz*t^2; F = 2rzt;
	void s_p_test_quadric_rzt(const std::string& file_name = "ScalarParabolicQuadricRZT.txt");
	
	// U = exp(t); F = exp(t)/r^2 * (1+r^2).
	void s_p_test_exponential_t(const std::string& file_name = "ScalarParabolicExponentialT.txt");
	// U = r*exp(t); F = r*exp(t)
	void s_p_test_exponential_rt(const std::string& file_name = "ScalarParabolicExponentialRT.txt");
	// U = rz*exp(t); F = rz*exp(t)
	void s_p_test_exponential_rzt(const std::string& file_name = "ScalarParabolicExponentialRZT.txt");

	// U = sin(t); F = sin(t)/r^2 + cos(t)
	void s_p_test_trigonometric_t(const std::string& file_name = "ScalarParabolicTrigonometricT.txt");
	// U = r*sin(t); F = r*cos(t)
	void s_p_test_trigonometric_rt(const std::string& file_name = "ScalarParabolicTrigonometricRT.txt");
	// U = rz*sin(t); F = rz*cos(t)
	void s_p_test_trigonometric_rzt(const std::string& file_name = "ScalarParabolicTrigonometricRZT.txt");
#pragma endregion

#pragma region VectorTests

	// Elliptic tests.

	void v_e_test_constant(const std::string& file_name);

	void v_e_test_linear_x(const std::string& file_name);
	void v_e_test_linear_y(const std::string& file_name);
	void v_e_test_linear_z(const std::string& file_name);
	void v_e_test_linear_xy(const std::string& file_name);
	void v_e_test_linear_xz(const std::string& file_name);
	void v_e_test_linear_yz(const std::string& file_name);
	void v_e_test_linear_xyz(const std::string& file_name);
	
	void v_e_test_quadric_x(const std::string& file_name);
	void v_e_test_quadric_y(const std::string& file_name);
	void v_e_test_quadric_z(const std::string& file_name);
	void v_e_test_quadric_xy(const std::string& file_name);
	void v_e_test_quadric_xz(const std::string& file_name);
	void v_e_test_quadric_yz(const std::string& file_name);
	void v_e_test_quadric_xyz(const std::string& file_name);
	
	void v_e_test_exponential_x(const std::string& file_name);
	void v_e_test_exponential_y(const std::string& file_name);
	void v_e_test_exponential_z(const std::string& file_name);
	void v_e_test_exponential_xy(const std::string& file_name);
	void v_e_test_exponential_xz(const std::string& file_name);
	void v_e_test_exponential_yz(const std::string& file_name);
	void v_e_test_exponential_xyz(const std::string& file_name);
	
	void v_e_test_trigonometric_x(const std::string& file_name);
	void v_e_test_trigonometric_y(const std::string& file_name);
	void v_e_test_trigonometric_z(const std::string& file_name);
	void v_e_test_trigonometric_xy(const std::string& file_name);
	void v_e_test_trigonometric_xz(const std::string& file_name);
	void v_e_test_trigonometric_yz(const std::string& file_name);
	void v_e_test_trigonometric_xyz(const std::string& file_name);

	// Parabolic tests.

	void v_p_test_constant(const std::string& file_name);

	void v_p_test_linear_t(const std::string& file_name);
	void v_p_test_linear_xt(const std::string& file_name);
	void v_p_test_linear_yt(const std::string& file_name);
	void v_p_test_linear_zt(const std::string& file_name);
	void v_p_test_linear_xyt(const std::string& file_name);
	void v_p_test_linear_xzt(const std::string& file_name);
	void v_p_test_linear_yzt(const std::string& file_name);
	void v_p_test_linear_xyzt(const std::string& file_name);

	void v_p_test_quadric_t(const std::string& file_name);
	void v_p_test_quadric_xt(const std::string& file_name);
	void v_p_test_quadric_yt(const std::string& file_name);
	void v_p_test_quadric_zt(const std::string& file_name);
	void v_p_test_quadric_xyt(const std::string& file_name);
	void v_p_test_quadric_xzt(const std::string& file_name);
	void v_p_test_quadric_yzt(const std::string& file_name);
	void v_p_test_quadric_xyzt(const std::string& file_name);

	void v_p_test_exponential_t(const std::string& file_name);
	void v_p_test_exponential_xt(const std::string& file_name);
	void v_p_test_exponential_yt(const std::string& file_name);
	void v_p_test_exponential_zt(const std::string& file_name);
	void v_p_test_exponential_xyt(const std::string& file_name);
	void v_p_test_exponential_xzt(const std::string& file_name);
	void v_p_test_exponential_yzt(const std::string& file_name);
	void v_p_test_exponential_xyzt(const std::string& file_name);
	
	void v_p_test_trigonometric_t(const std::string& file_name);
	void v_p_test_trigonometric_xt(const std::string& file_name);
	void v_p_test_trigonometric_yt(const std::string& file_name);
	void v_p_test_trigonometric_zt(const std::string& file_name);
	void v_p_test_trigonometric_xyt(const std::string& file_name);
	void v_p_test_trigonometric_xzt(const std::string& file_name);
	void v_p_test_trigonometric_yzt(const std::string& file_name);
	void v_p_test_trigonometric_xyzt(const std::string& file_name);
#pragma endregion
};