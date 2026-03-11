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
using field2D    = std::pair<std::array<size_t, 4>, std::array<double, 3>>;

// Scalar function f(r, z, t) => const.
using function2D = std::function<double(double, double, double)>;

// [0] -> x
// [1] -> y
// [2] -> z
using vector3D	 = std::array<double, 3>;

// Vector function F(x, y, z, t) => vector
using function3D = std::function<vector3D(double, double, double, double)>;


namespace Tests {
	const std::string _test_output_path = "..\\Data\\Output\\EquationTests\\";

	// Just test method. Should be implemented into direct task class.
	[[maybe_unused]]
	auto get_solution_at_point(std::shared_ptr<ISpaceMesh>
							 , std::shared_ptr<INumericalMethod>
							 , std::shared_ptr<IPoint>
							 , const double&) -> std::shared_ptr<IPoint>;

	[[maybe_unused]]
	auto get_solution_at_point1(std::shared_ptr<ISpaceMesh>
							  , std::shared_ptr<TimeMesh>
							  , std::shared_ptr<INumericalMethod>
							  , std::shared_ptr<IPoint>
							  , const double&) -> std::shared_ptr<IPoint>;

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

	auto scalar_test_buffer_generator(const double&, const double&, const size_t&,
									  const double&, const double&, const size_t&) -> std::shared_ptr<SimpleCylindrical2DBuffer>;

	auto time_buffer_generator(const double&, const double&, const size_t&) -> std::shared_ptr<TimeBuffer>;

	void generate_random_points(std::vector<std::shared_ptr<PointRZ>>&
							  , const size_t&
							  , const double&, const double&
							  , const double&, const double&);
	
	void generate_random_points(std::vector<std::shared_ptr<PointRZ>>&
							  , std::vector<double>&
							  , const size_t&
							  , const double&, const double&
							  , const double&, const double&
							  , const double&, const double&);


	// Elliptic tests.
	// Equation:
	// -1/r d/dr (r du/dr) - (d^2 u / dz^2) + u/r^2 = f

	void elliptic_test_engine(std::ostream&, const size_t&
							, const double&, const double&, size_t&
							, const double&, const double&, size_t& , const size_t&
							, std::shared_ptr<function2D>, std::shared_ptr<function2D>
							, std::shared_ptr<std::vector<function2D>>);
	
	void parabolic_test_engine(std::ostream&, const size_t&
							 , const double&, const double&, size_t&
							 , const double&, const double&, size_t& , const size_t&
							 , std::shared_ptr<function2D>, std::shared_ptr<function2D>
							 , std::shared_ptr<std::vector<function2D>>
							 , const double&, const double&, size_t&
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

	auto vector_test_buffer_generator(const double&, const double&, const size_t&,
									  const double&, const double&, const size_t&,
									  const double&, const double&, const size_t&) -> std::shared_ptr<SimpleCartesian3DBuffer>;
	
	void elliptic_test_engine(std::ostream&, const size_t&
							, const double&, const double&, size_t&
							, const double&, const double&, size_t&
							, const double&, const double&, size_t&, const size_t&
							, std::shared_ptr<function3D>, std::shared_ptr<function3D>
							, std::shared_ptr<std::vector<function3D>>);

	void parabolic_test_engine(std::ostream&, const size_t&
							 , const double&, const double&, size_t&
							 , const double&, const double&, size_t&
							 , const double&, const double&, size_t&, const size_t&
							 , std::shared_ptr<function3D>, std::shared_ptr<function3D>
							 , std::shared_ptr<std::vector<function3D>>
							 , const double&, const double&, size_t&
							 , std::shared_ptr<function3D>);

	
	void generate_random_points(std::vector<std::shared_ptr<PointXYZ>>&
							  , const size_t&
							  , const double&, const double&
							  , const double&, const double&
							  , const double&, const double&);

	void generate_random_points(std::vector<std::shared_ptr<PointXYZ>>&
							  , std::vector<double>&
							  , const size_t&
							  , const double&, const double&
							  , const double&, const double&
							  , const double&, const double&
							  , const double&, const double&);


	template <typename T>
	void print_latex_template_line(std::ostream& stream_out,
		const T& X, const T& Y, const T& Z,
		const T& t,
		const T& ansX, const T& ansY, const T& ansZ,
		const T& num_ansX, const T& num_ansY, const T& num_ansZ,
		const T& abs_diffX, const T& abs_diffY, const T& abs_diffZ,
		const T& rel_diffX, const T& rel_diffY, const T& rel_diffZ) {
		stream_out << std::setprecision(4)
				   << std::setw(5) << X << " \\\\ " 
									<< Y << " \\\\ " 
									<< Z << " & " << t << " & ";
		
		stream_out << std::scientific << std::setprecision(6)
				   << std::setw(13) << ansX << " \\\\ " 
									<< ansY << " \\\\ " 
									<< ansZ << " & ";
		
		stream_out << std::scientific << std::setprecision(6)
				   << std::setw(13) << num_ansX << " \\\\ " 
									<< num_ansY << " \\\\ " 
									<< num_ansZ << " & ";

		stream_out << std::scientific << std::setprecision(6)
				   << std::setw(13) << abs_diffX << " \\\\ " 
									<< abs_diffY << " \\\\ " 
									<< abs_diffZ << " & ";

		stream_out << std::scientific << std::setprecision(6)
				   << std::setw(13) << rel_diffX << " \\\\ " 
									<< rel_diffY << " \\\\ " 
									<< rel_diffZ << "\\\\" 
				   << std::endl << "\\hline" << std::endl;
	}



	template <typename T1, typename T2>
	void print_latex_template_line1(std::ostream& stream_out
								  , const T1& iter
								  , const T2& abs_diffX, const T2& abs_diffY, const T2& abs_diffZ
								  , const T2& kekX, const T2& kekY, const T2& kekZ
								  , const T2& log_kekX, const T2& log_kekY, const T2& log_kekZ) {
		
		stream_out << iter << " & ";
		
		stream_out << std::scientific << std::setprecision(6)
					 << std::setw(13) << abs_diffX << " \\\\ "
									  << abs_diffY << " \\\\ "
									  << abs_diffZ << " & ";
		
		stream_out << std::scientific << std::setprecision(6)
					 << std::setw(13) << kekX << " \\\\ "
									  << kekY << " \\\\ "
									  << kekZ << " & ";
		
		stream_out << std::scientific << std::setprecision(6)
					 << std::setw(13) << log_kekX << " \\\\ "
									  << log_kekY << " \\\\ "
									  << log_kekZ << "\\\\"
		<< std::endl << "\\hline" << std::endl;

	}

	// Elliptic tests.
	// Equation:
	// rot(rot(A)) + A = F

	// A = (3, 2, 1); F = (3, 2, 1).
	void v_e_test_constant(const std::string& file_name = "VectorEllipticConstant.txt");



	// A = (0, x, 1 + x); F = (0, x, 1 + x).
	void v_e_test_linear_x(const std::string& file_name   = "VectorEllipticLinearX.txt");
	// A = (y, 0, 1 + y); F = (y, 0, 1 + y).
	void v_e_test_linear_y(const std::string& file_name   = "VectorEllipticLinearY.txt");
	// A = (1 + z, z, 0); F = (1 + z, z, 0).
	void v_e_test_linear_z(const std::string& file_name   = "VectorEllipticLinearZ.txt");
	// A = (y, x, x + y); F = (y, x, x + y).
	void v_e_test_linear_xy(const std::string& file_name  = "VectorEllipticLinearXY.txt");
	// A = (z, x + z, x); F = (z, x + z, x).
	void v_e_test_linear_xz(const std::string& file_name  = "VectorEllipticLinearXZ.txt");
	// A = (y + z, z, y); F = (y + z, z, y).
	void v_e_test_linear_yz(const std::string& file_name  = "VectorEllipticLinearYZ.txt");
	// A = (y + z, x + z, x + y); F = (y + z, x + z, x + y).
	void v_e_test_linear_xyz(const std::string& file_name = "VectorEllipticLinearXYZ.txt");
	


	// A = (0, x*x, x*x); F = (0, x*x - 2, x*x - 2).
	void v_e_test_quadric_x(const std::string& file_name   = "VectorEllipticQuadricX.txt");
	// A = (y*y, 0, y*y); F = (y*y - 2, 0, y*y - 2).
	void v_e_test_quadric_y(const std::string& file_name   = "VectorEllipticQuadricY.txt");
	// A = (z*z, z*z, 0); F = (z*z - 2, z*z - 2, 0).
	void v_e_test_quadric_z(const std::string& file_name   = "VectorEllipticQuadricZ.txt");
	// A = (y*y, x*x, x*x+y*y); F = (y*y - 2, x*x - 2, x*x+y*y - 4).
	void v_e_test_quadric_xy(const std::string& file_name  = "VectorEllipticQuadricXY.txt");
	// A = (z*z, x*x + z*z, x*x); F = (z*z - 2, x*x + z*z - 4, x*x - 2).
	void v_e_test_quadric_xz(const std::string& file_name  = "VectorEllipticQuadricXZ.txt");
	// A = (y*y+z*z, z*z, y*y); F = (y*y+z*z - 4, z*z - 2, y*y - 2).
	void v_e_test_quadric_yz(const std::string& file_name  = "VectorEllipticQuadricYZ.txt");
	// A = (y*y+z*z, x*x+z*z, x*x+y*y); F = (y*y+z*z - 4, x*x+z*z - 4, x*x+y*y - 4).
	void v_e_test_quadric_xyz(const std::string& file_name = "VectorEllipticQuadricXYZ.txt");
	


	// A = (0, exp(x), exp(x + 1)); F = (0, 0, 0).
	void v_e_test_exponential_x(const std::string& file_name   = "VectorEllipticExponentialX.txt");
	// A = (exp(y), 0, exp(y + 1)); F = (0, 0, 0).
	void v_e_test_exponential_y(const std::string& file_name   = "VectorEllipticExponentialY.txt");
	// A = (exp(1 + z), exp(z), 0); F = (0, 0, 0).
	void v_e_test_exponential_z(const std::string& file_name   = "VectorEllipticExponentialZ.txt");
	// A = (exp(y), 0, exp(x)); F = (0, 0, 0).
	void v_e_test_exponential_xy(const std::string& file_name  = "VectorEllipticExponentialXY.txt");
	// A = (0, exp(z), exp(x)); F = (0, 0, 0).
	void v_e_test_exponential_xz(const std::string& file_name  = "VectorEllipticExponentialXZ.txt");
	// A = (exp(y), exp(z), 0); F = (0, 0, 0).
	void v_e_test_exponential_yz(const std::string& file_name  = "VectorEllipticExponentialYZ.txt");
	// A = (exp(y), exp(z), exp(x)); F = (0, 0, 0).
	void v_e_test_exponential_xyz(const std::string& file_name = "VectorEllipticExponentialXYZ.txt");
	
	
	// A = (0, 0, sin(x)); F = (0, 0, 2*sin(x)).
	void v_e_test_trigonometric_x(const std::string& file_name   = "VectorEllipticTrigonometricX.txt");
	// A = (sin(y), 0, 0); F = (2*sin(y), 0, 0).
	void v_e_test_trigonometric_y(const std::string& file_name   = "VectorEllipticTrigonometricY.txt");
	// A = (0, sin(z), 0); F = (0, 2*sin(z), 0).
	void v_e_test_trigonometric_z(const std::string& file_name   = "VectorEllipticTrigonometricZ.txt");
	// A = (sin(y), 0, sin(x)); F = (2*sin(y), 0, 2*sin(x)).
	void v_e_test_trigonometric_xy(const std::string& file_name  = "VectorEllipticTrigonometricXY.txt");
	// A = (0, sin(z), sin(x)); F = (0, 2*sin(z), 2*sin(x)).
	void v_e_test_trigonometric_xz(const std::string& file_name  = "VectorEllipticTrigonometricXZ.txt");
	// A = (sin(y), sin(z), 0); F = (2*sin(y), 2*sin(z), 0).
	void v_e_test_trigonometric_yz(const std::string& file_name  = "VectorEllipticTrigonometricYZ.txt");
	// A = (sin(y), sin(z), sin(x)); F = (2*sin(y), 2*sin(z), 2*sin(x)).
	void v_e_test_trigonometric_xyz(const std::string& file_name = "VectorEllipticTrigonometricXYZ.txt");

	// Parabolic tests.
	// Equation:
	// rot(rot(A)) + A + dA / dt = F

	// A = (3, 2, 1); F = (3, 2, 1)
	void v_p_test_constant(const std::string& file_name = "VectorParabolicConstant.txt");

	
	// A = (t, t, t); F = (t + 1, t + 1, t + 1)
	void v_p_test_linear_t(const std::string& file_name = "VectorParabolicLinearT.txt");
	// A = (0, 0, x + t); F = (0, 0, x + t + 1)
	void v_p_test_linear_xt(const std::string& file_name = "VectorParabolicLinearXT.txt");
	// A = (y + t, 0, 0); F = (y + t + 1, 0, 0)
	void v_p_test_linear_yt(const std::string& file_name = "VectorParabolicLinearYT.txt");
	// A = (0, z + t, 0); F = (0, z + t + 1, 0)
	void v_p_test_linear_zt(const std::string& file_name = "VectorParabolicLinearZT.txt");
	// A = (y + t, 0, x + t); F = (y + t + 1, 0, x + t + 1)
	void v_p_test_linear_xyt(const std::string& file_name = "VectorParabolicLinearXYT.txt");
	// A = (0, z + t, x + t); F = (0, z + t + 1, x + t + 1)
	void v_p_test_linear_xzt(const std::string& file_name = "VectorParabolicLinearXZT.txt");
	// A = (y + t, z + t, 0); F = (y + t + 1, z + t + 1, 0)
	void v_p_test_linear_yzt(const std::string& file_name = "VectorParabolicLinearYZT.txt");
	// A = (y + t, x + t, z + t); F = (y + t + 1, x + t + 1, z + t + 1)
	void v_p_test_linear_xyzt(const std::string& file_name = "VectorParabolicLinearXYZT.txt");

	// A = (t*t, t*t, t*t); F = (t*t + 2t, t*t + 2t, t*t + 2t)
	void v_p_test_quadric_t(const std::string& file_name = "VectorParabolicQuadricT.txt");
	// A = (0, 0, x + t*t); F = (0, 0, x + t*t + 2t)
	void v_p_test_quadric_xt(const std::string& file_name = "VectorParabolicQuadricXT.txt");
	// A = (y + t*t, 0, 0); F = (y + t*t + 2t, 0, 0)
	void v_p_test_quadric_yt(const std::string& file_name = "VectorParabolicQuadricYT.txt");
	// A = (0, z + t*t, 0); F = (0, z + t*t + 2t, 0)
	void v_p_test_quadric_zt(const std::string& file_name = "VectorParabolicQuadricZT.txt");
	// A = (y + t*t, 0, x + t*t); F = (y + t*t + 2t, 0, x + t*t + 2t)
	void v_p_test_quadric_xyt(const std::string& file_name = "VectorParabolicQuadricXYT.txt");
	// A = (0, z + t*t, x + t*t); F = (0, z + t*t + 2t, z + t*t + 2t)
	void v_p_test_quadric_xzt(const std::string& file_name = "VectorParabolicQuadricXZT.txt");
	// A = (y + t*t, z + t*t, 0); F = (y + t*t + 2t, z + t*t + 2t, 0)
	void v_p_test_quadric_yzt(const std::string& file_name = "VectorParabolicQuadricYZT.txt");
	// A = (y + t*t, z + t*t, x + t*t); F = (y + t*t + 2t, z + t*t + 2t, x + t*t + 2t)
	void v_p_test_quadric_xyzt(const std::string& file_name = "VectorParabolicQuadricXYZT.txt");

	// A = (exp(t), exp(t), exp(t)); F = (2exp(t), 2exp(t), 2exp(t))
	void v_p_test_exponential_t(const std::string& file_name = "VectorParabolicExponentialT.txt");
	// A = (0, 0, x + exp(t)); F = (0, 0, x + 2exp(t))
	void v_p_test_exponential_xt(const std::string& file_name = "VectorParabolicExponentialXT.txt");
	// A = (y + exp(t), 0, 0); F = (y + 2exp(t), 0, 0)
	void v_p_test_exponential_yt(const std::string& file_name = "VectorParabolicExponentialYT.txt");
	// A = (0, z + exp(t), 0); F = (0, z + 2exp(t), 0)
	void v_p_test_exponential_zt(const std::string& file_name = "VectorParabolicExponentialZT.txt");
	// A = (y + exp(t), z + exp(t), 0); F = (y + 2exp(t), z + 2exp(t), 0)
	void v_p_test_exponential_xyt(const std::string& file_name = "VectorParabolicExponentialXYT.txt");
	// A = (0, z + exp(t), x + exp(t)); F = (0, z + 2exp(t), x + 2exp(t))
	void v_p_test_exponential_xzt(const std::string& file_name = "VectorParabolicExponentialXZT.txt");
	// A = (y + exp(t), z + exp(t), 0); F = (y + 2exp(t), z + 2exp(t), 0)
	void v_p_test_exponential_yzt(const std::string& file_name = "VectorParabolicExponentialYZT.txt");
	// A = (y + exp(t), z + exp(t), x + exp(t)); F = (y + 2exp(t), z + 2exp(t), x + 2exp(t))
	void v_p_test_exponential_xyzt(const std::string& file_name = "VectorParabolicExponentialXYZT.txt");
	
	// A = (sin(t), cos(t), sin(t)+cos(t)); F = (cos(t), -sin(t), cos(t) - sin(t))
	void v_p_test_trigonometric_t(const std::string& file_name = "VectorParabolicTrigonometricXYZT.txt");
	// A = (0, 0, x + sin(t)); F = (0, 0, x + sin(t) + cos(t))
	void v_p_test_trigonometric_xt(const std::string& file_name = "VectorParabolicTrigonometricXYZT.txt");
	// A = (y + sin(t), 0, 0); F = (y + sin(t) + cos(t), 0, 0)
	void v_p_test_trigonometric_yt(const std::string& file_name = "VectorParabolicTrigonometricXYZT.txt");
	// A = (0, z + sin(t), 0); F = (0, z + sin(t) + cos(t), 0)
	void v_p_test_trigonometric_zt(const std::string& file_name = "VectorParabolicTrigonometricXYZT.txt");
	// A = (y + sin(t), 0, x + sin(t)); F = (y + sin(t) + cos(t), 0, x + sin(t) + cos(t))
	void v_p_test_trigonometric_xyt(const std::string& file_name = "VectorParabolicTrigonometricXYZT.txt");
	// A = (0, z + sin(t), x + sin(t)); F = (0, z + sin(t) + cos(t), x + sin(t) + cos(t))
	void v_p_test_trigonometric_xzt(const std::string& file_name = "VectorParabolicTrigonometricXYZT.txt");
	// A = (y + sin(t), z + sin(t), 0); F = (y + sin(t) + cos(t), z + sin(t) + cos(t), 0)
	void v_p_test_trigonometric_yzt(const std::string& file_name = "VectorParabolicTrigonometricXYZT.txt");
	// A = (y + sin(t), z + sin(t), x + sin(t)); F = (y + sin(t) + cos(t), z + sin(t) + cos(t), x + sin(t) + cos(t))
	void v_p_test_trigonometric_xyzt(const std::string& file_name = "VectorParabolicTrigonometricXYZT.txt");
#pragma endregion




#pragma region VectorHexahedronTests

	const size_t surfaces_x = 3;
	const size_t surfaces_y = 3;
	const size_t surfaces_z = 3;

	const std::vector<std::array<double, 3>> default_points = {
		{ 0.0, 0.0, 0.0 }, { 0.5, 0.0, 0.0 }, { 1.0, 0.0, 0.0 },
		{ 0.0, 0.5, 0.0 }, { 0.5, 0.5, 0.0 }, { 1.0, 0.5, 0.0 },
		{ 0.0, 1.0, 0.0 }, { 0.5, 1.0, 0.0 }, { 1.0, 1.0, 0.0 },

		{ 0.0, 0.0, 0.5 }, { 0.5, 0.0, 0.5 }, { 1.0, 0.0, 0.5 },
		{ 0.0, 0.5, 0.5 }, { 0.5, 0.5, 0.5 }, { 1.0, 0.5, 0.5 },
		{ 0.0, 1.0, 0.5 }, { 0.5, 1.0, 0.5 }, { 1.0, 1.0, 0.5 },

		{ 0.0, 0.0, 1.0 }, { 0.5, 0.0, 1.0 }, { 1.0, 0.0, 1.0 },
		{ 0.0, 0.5, 1.0 }, { 0.5, 0.5, 1.0 }, { 1.0, 0.5, 1.0 },
		{ 0.0, 1.0, 1.0 }, { 0.5, 1.0, 1.0 }, { 1.0, 1.0, 1.0 } };

	const std::vector<std::array<double, 3>> isoparametric_points = {
		{ 0.0, 0.0, 0.2 }, { 0.5, 0.0, 0.1 }, { 1.0, 0.0, 0.0 },
		{ 0.0, 0.5, 0.3 }, { 0.5, 0.5, 0.2 }, { 1.0, 0.5, 0.1 },
		{ 0.0, 1.0, 0.4 }, { 0.5, 1.0, 0.3 }, { 1.0, 1.0, 0.2 },

		{ 0.25, 0.25, 0.5 }, { 0.5, 0.25, 0.5 }, { 0.75, 0.25, 0.5 },
		{ 0.25, 0.5,  0.5 }, { 0.5, 0.5,  0.6 }, { 0.75, 0.5,  0.5 },
		{ 0.25, 0.75, 0.5 }, { 0.5, 0.75, 0.5 }, { 0.75, 0.75, 0.5 },

		{ 0.0, 0.0, 1.0 }, { 0.5, 0.0, 1.1 }, { 1.0, 0.0, 1.2 },
		{ 0.0, 0.5, 1.1 }, { 0.5, 0.5, 1.2 }, { 1.0, 0.5, 1.3 },
		{ 0.0, 1.0, 1.2 }, { 0.5, 1.0, 1.3 }, { 1.0, 1.0, 1.4 } };

	const size_t fields_amount = 1;

	const std::vector<field3D> fields = {
		{{ 0, 2, 0, 2, 0, 2 }, { 1.0, 1.0, 1.0 }} };

	const size_t borders_amount = 6;
	const std::vector<std::array<size_t, 8>> borders = {
			{ 1, 1, 0, 2, 0, 2, 0, 0 },
			{ 1, 1, 0, 2, 0, 2, 2, 2 },
			{ 1, 1, 0, 2, 0, 0, 0, 2 },
			{ 1, 1, 0, 2, 2, 2, 0, 2 },
			{ 1, 1, 0, 0, 0, 2, 0, 2 },
			{ 1, 1, 2, 2, 0, 2, 0, 2 } };

	void generate_random_points(std::vector<std::shared_ptr<PointXYZ>>&
							  , const size_t&
							  , const std::vector<std::shared_ptr<PointXYZ>>&);

	void generate_random_points(std::vector<std::shared_ptr<PointXYZ>>&
							  , std::vector<double>& , const size_t&
							  , const std::vector<std::shared_ptr<PointXYZ>>&
							  , const double&, const double&);

	void generate_random_points(std::vector<double>&
							  , const size_t&
							  , const double&, const double&);

	auto vector_test_buffer_generator(const std::vector<std::array<double, 3>>&,
									  const size_t&, const size_t&, const size_t&) -> std::shared_ptr<CurvedCartesian3DBuffer>;


	void elliptic_test_engine(std::ostream&, const size_t&
							, const std::vector<std::array<double, 3>>&	
							, const size_t&
							, std::shared_ptr<function3D>, std::shared_ptr<function3D>
							, std::shared_ptr<std::vector<function3D>>);

	void parabolic_test_engine(std::ostream&, const size_t&
							 , const std::vector<std::array<double, 3>>&
							 , const size_t&
							 , std::shared_ptr<function3D>, std::shared_ptr<function3D>
							 , std::shared_ptr<std::vector<function3D>>
							 , const double&, const double&, size_t&
							 , std::shared_ptr<function3D>);



	// Elliptic tests.
	// Equation:
	// rot(rot(A)) + A = F

	// Default mesh.

	// A = (3, 2, 1); F = (3, 2, 1).
	void hex_v_e_test_constant_default_mesh(const std::string& file_name = "DefaultHexahedronVectorEllipticConstant.txt");
	// A = (y, z, x); F = (y, z, x).
	void hex_v_e_test_linear_default_mesh(const std::string& file_name = "DefaultHexahedronVectorEllipticLinearXYZ.txt");
	// A = (y*y, z*z, x*x); F = (y*y-2, z*z-2, x*x-2).
	void hex_v_e_test_quadric_default_mesh(const std::string& file_name = "DefaultHexahedronVectorEllipticQuadricXYZ.txt");
	// A = (exp(y), exp(z), exp(x)); F = (0, 0, 0).
	void hex_v_e_test_exponential_default_mesh(const std::string& file_name = "DefaultHexahedronVectorEllipticExponentialXYZ.txt");
	// A = (sin(y), sin(z), sin(x)); F = (2*sin(y), 2*sin(z), 2*sin(x)).
	void hex_v_e_test_trigonometric_default_mesh(const std::string& file_name = "DefaultHexahedronVectorEllipticTrigonometricXYZ.txt");


	// Isoparametric mesh.

	// A = (3, 2, 1); F = (3, 2, 1).
	void hex_v_e_test_constant_isoparametric_mesh(const std::string& file_name = "IsoparametricHexahedronVectorEllipticConstant.txt");
	// A = (y, z, x); F = (y, z, x).
	void hex_v_e_test_linear_isoparametric_mesh(const std::string& file_name = "IsoparametricHexahedronVectorEllipticLinearXYZ.txt");
	// A = (y*y, z*z, x*x); F = (y*y-2, z*z-2, x*x-2).
	void hex_v_e_test_quadric_isoparametric_mesh(const std::string& file_name = "IsoparametricHexahedronVectorEllipticQuadricXYZ.txt");
	// A = (exp(y), exp(z), exp(x)); F = (0, 0, 0).
	void hex_v_e_test_exponential_isoparametric_mesh(const std::string& file_name = "IsoparametricHexahedronVectorEllipticExponentialXYZ.txt");
	// A = (sin(y), sin(z), sin(x)); F = (2*sin(y), 2*sin(z), 2*sin(x)).
	void hex_v_e_test_trigonometric_isoparametric_mesh(const std::string& file_name = "IsoparametricHexahedronVectorEllipticTrigonometricXYZ.txt");



	// Parabolic tests.
	// Equation:
	// rot(rot(A)) + A + dA/dt = F

	// Default mesh.

	// A = (3, 2, 1); F = (3, 2, 1).
	void hex_v_p_test_constant_default_mesh(const std::string& file_name = "DefaultHexahedronVectorParabolicConstant.txt");
	// A = (y + t, z + t, x + t); F = (y + t + 1, z + t + 1, x + t + 1).
	void hex_v_p_test_linear_default_mesh0(const std::string& file_name = "DefaultHexahedronVectorParabolicLinearXYZT.txt");
	// A = (t, t, t); F = (t + 1, t + 1, t + 1).
	void hex_v_p_test_linear_default_mesh1(const std::string& file_name = "DefaultHexahedronVectorParabolicLinearT.txt");
	// A = (y + t*t, z + t*t, x + t*t); F = (y + t*t + 2t, z + t*t + 2t, x + t*t + 2t).
	void hex_v_p_test_quadric_default_mesh0(const std::string& file_name = "DefaultHexahedronVectorParabolicQuadricXYZT.txt");
	// A = (t*t, t*t, t*t); F = (t*t+2t, t*t+2t, t*t+2t).
	void hex_v_p_test_quadric_default_mesh1(const std::string& file_name = "DefaultHexahedronVectorParabolicQuadricT.txt");
	// A = (y + exp(t), z + exp(t), x + exp(t)); F = (y + 2exp(t), z + 2exp(t), x + 2exp(t)).
	void hex_v_p_test_exponential_default_mesh0(const std::string& file_name = "DefaultHexahedronVectorParabolicExponentialXYZT.txt");
	// A = (exp(t), exp(t), exp(t)); F = (2exp(t), 2exp(t), 2exp(t)).
	void hex_v_p_test_exponential_default_mesh1(const std::string& file_name = "DefaultHexahedronVectorParabolicExponentialT.txt");
	// A = (y + sin(t), z + sin(t), x + sin(t)); F = (y + sin(t) + cos(t), z + sin(t) + cos(t), x + sin(t) + cos(t)).
	void hex_v_p_test_trigonometric_default_mesh0(const std::string& file_name = "DefaultHexahedronVectorParabolicTrigonometricXYZT.txt");
	// A = (sin(t), sin(t), sin(t)); F = (sin(t) + cos(t), sin(t) + cos(t), sin(t) + cos(t)).
	void hex_v_p_test_trigonometric_default_mesh1(const std::string& file_name = "DefaultHexahedronVectorParabolicTrigonometricT.txt");


	// Isoparametric mesh.

	// A = (3, 2, 1); F = (3, 2, 1).
	void hex_v_p_test_constant_isoparametric_mesh(const std::string& file_name = "IsoparametricHexahedronVectorParabolicConstant.txt");
	// A = (y + t, z + t, x + t); F = (y + t + 1, z + t + 1, x + t + 1).
	void hex_v_p_test_linear_isoparametric_mesh0(const std::string& file_name = "IsoparametricHexahedronVectorParabolicLinearXYZT.txt");
	// A = (t, t, t); F = (t + 1, t + 1, t + 1).
	void hex_v_p_test_linear_isoparametric_mesh1(const std::string& file_name = "IsoparametricHexahedronVectorParabolicLinearT.txt");
	// A = (y + t*t, z + t*t, x + t*t); F = (y + t*t + 2t, z + t*t + 2t, x + t*t + 2t).
	void hex_v_p_test_quadric_isoparametric_mesh0(const std::string& file_name = "IsoparametricHexahedronVectorParabolicQuadricXYZT.txt");
	// A = (t*t, t*t, t*t); F = (t*t+2t, t*t+2t, t*t+2t).
	void hex_v_p_test_quadric_isoparametric_mesh1(const std::string& file_name = "IsoparametricHexahedronVectorParabolicQuadricT.txt");
	// A = (y + exp(t), z + exp(t), x + exp(t)); F = (y + 2exp(t), z + 2exp(t), x + 2exp(t)).
	void hex_v_p_test_exponential_isoparametric_mesh0(const std::string& file_name = "IsoparametricHexahedronVectorParabolicExponentialXYZT.txt");
	// A = (exp(t), exp(t), exp(t)); F = (2exp(t), 2exp(t), 2exp(t)).
	void hex_v_p_test_exponential_isoparametric_mesh1(const std::string& file_name = "IsoparametricHexahedronVectorParabolicExponentialT.txt");
	// A = (y + sin(t), z + sin(t), x + sin(t)); F = (y + sin(t) + cos(t), z + sin(t) + cos(t), x + sin(t) + cos(t)).
	void hex_v_p_test_trigonometric_isoparametric_mesh0(const std::string& file_name = "IsoparametricHexahedronVectorParabolicTrigonometricXYZT.txt");	
	// A = (sin(t), sin(t), sin(t)); F = (sin(t) + cos(t), sin(t) + cos(t), sin(t) + cos(t)).
	void hex_v_p_test_trigonometric_isoparametric_mesh1(const std::string& file_name = "IsoparametricHexahedronVectorParabolicTrigonometricT.txt");
#pragma endregion
};