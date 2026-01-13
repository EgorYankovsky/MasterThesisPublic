#include "TestsHeader.h"

#pragma region ScalarTests
auto 
Tests::scalar_test_buffer_generator(const double_t& gen_r_min, const double_t& gen_r_max
							      , const size_t& delims_r
							      , const double_t& gen_z_min, const double_t& gen_z_max
							      , const size_t& delims_z) -> std::shared_ptr<SimpleCylindrical2DBuffer>{

	decltype(auto) mesh_buffer = std::make_shared<SimpleCylindrical2DBuffer>(
		std::vector<double_t> {gen_r_min, gen_r_max},									// r
		std::vector<std::pair<size_t, double_t>> { {delims_r, 1.0}, },					// r delim
		std::vector<double_t> {gen_z_min, gen_z_max},									// z
		std::vector<std::pair<size_t, double_t>> { {delims_z, 1.0}},				// z delim
		1,																	// unique areas amount
		std::vector<field2D>{												// areas description
			{{0, 1, 0, 1}, { 1.0, 1.0, 1.0 }}},
		4,																	// unique borders amount
		std::vector<std::array<size_t, 6>>{
		std::array<size_t, 6>{ 1, 1, 0, 1, 0, 0 },							// borders description
			std::array<size_t, 6>{ 1, 1, 0, 1, 1, 1 },
			std::array<size_t, 6>{ 1, 1, 0, 0, 0, 1 },
			std::array<size_t, 6>{ 1, 1, 1, 1, 0, 1 }, }
	);
	return mesh_buffer;
}

void
Tests::generate_random_points(std::vector<std::shared_ptr<PointRZ>>& points
							, const size_t& random_test_points_amount
							, const double_t& r_min, const double_t& r_max
							, const double_t& z_min, const double_t& z_max) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double_t> dist_r(r_min, r_max);
	std::uniform_real_distribution<double_t> dist_z(z_min, z_max);
	for (size_t i(0); i < random_test_points_amount; ++i)
		points.push_back(std::make_shared<PointRZ>(dist_r(gen), dist_z(gen)));
}

void
Tests::elliptic_test_engine(std::ostream& output_stream
						  , const size_t& tests_iterations_amount
						  , const double_t& gen_r_min, const double_t& gen_r_max, size_t& delims_r
                          , const double_t& gen_z_min, const double_t& gen_z_max, size_t& delims_z
						  , const size_t& random_test_points_amount
						  , std::shared_ptr<function2D> test_u
						  , std::shared_ptr<function2D> right_side
						  , std::shared_ptr<std::vector<function2D>> BI) {

	std::vector<std::vector<double_t>> abs_diffs(tests_iterations_amount);
	for (size_t i(0); i < tests_iterations_amount; ++i) abs_diffs[i].resize(random_test_points_amount + 2);
	std::vector<std::shared_ptr<PointRZ>> points = {};
	generate_random_points(points, random_test_points_amount, gen_r_min, gen_r_max, gen_z_min, gen_z_max);

	decltype(auto) slvr = std::make_shared<PardisoSolver>();
	output_stream << "Approximation tests." << std::endl;
	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters r: " << delims_r << ". Delimeters z: " << delims_z << std::endl;
		decltype(auto) mesh_buffer = scalar_test_buffer_generator(gen_r_min, gen_r_max, delims_r,
			gen_z_min, gen_z_max, delims_z);
		decltype(auto) mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();

		// Add couple of mesh points to test points.
		if (points.size() == random_test_points_amount) {
			std::random_device rd;
			std::mt19937 gen_int(rd());
			std::uniform_int_distribution<int> dist_ind(0, mesh->points().size() - 1);
			decltype(auto) p1 = std::dynamic_pointer_cast<PointRZ>(mesh->point(dist_ind(rd))); points.push_back(p1);
			decltype(auto) p2 = std::dynamic_pointer_cast<PointRZ>(mesh->point(dist_ind(rd))); points.push_back(p2);
		}

		decltype(auto) num_fem_solver = FEM::create(
			mesh
			, right_side
			, BI
			, nullptr_t()
			, nullptr_t());

		num_fem_solver.set_solver(slvr);
		num_fem_solver.solve();
		decltype(auto) sln = num_fem_solver.get_solution();

		for (size_t i(0); i < sln.size(); ++i) {
			output_stream << "Solution index: " << i << std::endl;
			for (size_t gg(0); gg < 120; ++gg) output_stream << "-"; output_stream << std::endl;
			print_template_line<std::string>(output_stream, "R", "Z", "t", "U", "Uh", "|U - Uh|", "|U - Uh|/U");
			for (size_t j(0); j < points.size(); ++j) {
				decltype(auto) ans = test_u->operator()(points[j]->r, points[j]->z, 0.0);
				decltype(auto) points_indexes = mesh->get_points_indexes(points[j]);
				std::vector<double_t> q{};
				std::vector<std::shared_ptr<IPoint>> selected_points{};
				for (const auto& indx : points_indexes) q.push_back(sln[i](indx));
				for (const auto& indx : points_indexes) selected_points.push_back(mesh->point(indx));
				decltype(auto) ans_numeric = BasisFunctions::q4(q, selected_points, points[j]->r, points[j]->z);
				decltype(auto) abs_diff_curr = abs(ans - ans_numeric);
				decltype(auto) rel_diff_curr = abs((ans - ans_numeric) / ans);
				print_template_line<double_t>(output_stream, points[j]->r, points[j]->z, 0.0,
					ans, ans_numeric, abs_diff_curr, rel_diff_curr);
				abs_diffs[test_iter][j] = abs_diff_curr;
			}
			output_stream << std::endl << std::endl;
		}
		delims_r *= 2; delims_z *= 2;
	}

	// Convergence test
	output_stream << "Convergence tests." << std::endl;
	for (size_t i(0); i < random_test_points_amount; ++i) {
		output_stream << std::setprecision(8) << std::scientific <<
			"R: " << points[i]->r << " Z: " << points[i]->z << " t: " << 0.0 << std::endl;
		for (size_t gg(0); gg < 60; ++gg) output_stream << "-"; output_stream << std::endl;
		print_template_line1<std::string, std::string>(output_stream, "k", "|U - Uh|", "D1 / D2", "Log(D1 / D2)");
		for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
			if (test_iter == 0)
				print_template_line1<size_t, double_t>(output_stream, 1, abs_diffs[i][test_iter], 0.0, INFINITE);
			else {
				double_t kek(0.0);
				try {
					kek = abs_diffs[i][test_iter - 1] / abs_diffs[i][test_iter];
				}
				catch (const std::exception&) {
					kek = INFINITE;
				}
				print_template_line1<size_t, double_t>(output_stream, pow(2, test_iter), abs_diffs[i][test_iter], kek, log2(kek));
			}
		}
		output_stream << std::endl << std::endl << std::endl;
	}
}

void
Tests::parabolic_test_engine(std::ostream& output_stream
						   , const size_t& tests_iterations_amount
						   , const double_t& gen_r_min, const double_t& gen_r_max, size_t& delims_r
						   , const double_t& gen_z_min, const double_t& gen_z_max, size_t& delims_z
						   , const size_t& random_test_points_amount
						   , std::shared_ptr<function2D> test_u
						   , std::shared_ptr<function2D> right_side
						   , std::shared_ptr<std::vector<function2D>> BI
						   , const double_t& gen_t_min, const double_t& gen_t_max, size_t& delims_t
						   , std::shared_ptr<function2D> initial_condition) {
	
	std::vector<std::vector<double_t>> abs_diffs(tests_iterations_amount);

	
	// (1) Set random points generation.
	for (size_t i(0); i < tests_iterations_amount; ++i) abs_diffs[i].resize(random_test_points_amount + 2);
	std::vector<std::shared_ptr<PointRZ>> points = {};
	generate_random_points(points, random_test_points_amount, gen_r_min, gen_r_max, gen_z_min, gen_z_max);

	// (3) Set time parameters
	std::vector<double_t> times = { };
	decltype(auto) time_scheme = std::make_shared<ImplicitTimeScheme>(ImplicitTimeScheme::create(2));

	// (4) Set SLAE solver.
	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters r: " << delims_r << ". Delimeters z: " << delims_z
			<< ". Delimeters t:" << delims_t << std::endl;
		decltype(auto) mesh_buffer = scalar_test_buffer_generator(gen_r_min, gen_r_max, delims_r,
			gen_z_min, gen_z_max, delims_z);
		decltype(auto) mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();
		
		times = {};
		double_t ht = (gen_t_max - gen_t_min) / delims_t;
		for (size_t ti(0); ti < delims_t; ++ti) times.push_back(gen_t_min + ht * ti); times.push_back(gen_t_max);
		decltype(auto) ptimes = std::make_shared<std::vector<double_t>>(times);

		// Add couple of mesh points to test points.
		if (points.size() == random_test_points_amount) {
			std::random_device rd;
			std::mt19937 gen_int(rd());
			std::uniform_int_distribution<int> dist_ind(0, mesh->points().size() - 1);
			decltype(auto) p1 = std::dynamic_pointer_cast<PointRZ>(mesh->point(dist_ind(rd))); points.push_back(p1);
			decltype(auto) p2 = std::dynamic_pointer_cast<PointRZ>(mesh->point(dist_ind(rd))); points.push_back(p2);
		}

		decltype(auto) num_fem_solver = FEM::create(
			mesh
			, right_side
			, BI
			, nullptr_t()
			, nullptr_t()
			, time_scheme
			, initial_condition
			, ptimes);

		num_fem_solver.set_solver(slvr);
		num_fem_solver.solve();
		decltype(auto) sln = num_fem_solver.get_solution();

		for (size_t i(0); i < sln.size(); ++i) {
			output_stream << "Solution index: " << i << std::endl;
			for (size_t gg(0); gg < 120; ++gg) output_stream << "-"; output_stream << std::endl;
			print_template_line<std::string>(output_stream, "R", "Z", "t", "U", "Uh", "|U - Uh|", "|U - Uh|/U");
			for (size_t j(0); j < points.size(); ++j) {
				decltype(auto) ans = test_u->operator()(points[j]->r, points[j]->z, times[i]);
				decltype(auto) points_indexes = mesh->get_points_indexes(points[j]);
				std::vector<double_t> q{};
				std::vector<std::shared_ptr<IPoint>> selected_points{};
				for (const auto& indx : points_indexes) q.push_back(sln[i](indx));
				for (const auto& indx : points_indexes) selected_points.push_back(mesh->point(indx));
				decltype(auto) ans_numeric = BasisFunctions::q4(q, selected_points, points[j]->r, points[j]->z);
				decltype(auto) abs_diff_curr = abs(ans - ans_numeric);
				decltype(auto) rel_diff_curr = abs((ans - ans_numeric) / ans);
				print_template_line<double_t>(output_stream, points[j]->r, points[j]->z, times[i],
					ans, ans_numeric, abs_diff_curr, rel_diff_curr);
				abs_diffs[test_iter][j] = abs_diff_curr;
			}
			output_stream << std::endl << std::endl;
		}
		//delims_r *= 2; delims_z *= 2;
		delims_t *= 2;
	}

	// Convergence test
	output_stream << "Convergence tests." << std::endl;
	for (size_t i(0); i < random_test_points_amount; ++i) {
		output_stream << std::setprecision(8) << std::scientific <<
			"R: " << points[i]->r << " Z: " << points[i]->z << " t: " << 0.0 << std::endl;
		for (size_t gg(0); gg < 60; ++gg) output_stream << "-"; output_stream << std::endl;
		print_template_line1<std::string, std::string>(output_stream, "k", "|U - Uh|", "D1 / D2", "Log(D1 / D2)");
		for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
			if (test_iter == 0)
				print_template_line1<size_t, double_t>(output_stream, 1, abs_diffs[i][test_iter], 0.0, INFINITE);
			else {
				double_t kek(0.0);
				try {
					kek = abs_diffs[i][test_iter - 1] / abs_diffs[i][test_iter];
				}
				catch (const std::exception&) {
					kek = INFINITE;
				}
				print_template_line1<size_t, double_t>(output_stream, pow(2, test_iter), abs_diffs[i][test_iter], kek, log2(kek));
			}
		}
		output_stream << std::endl << std::endl << std::endl;
	}
}

void
Tests::s_e_test_constant(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;
		
		// (1) Set mesh parameters.
		const double_t gen_r_min = 1.0;	const double_t gen_r_max = 5.0; size_t delims_r = 4;

		const double_t gen_z_min = 0.0;	const double_t gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u     = std::make_shared<function2D>([](double_t r, double_t z, double_t t) -> double_t { return 4.0; });
		auto right_side = std::make_shared<function2D>([](double_t r, double_t z, double_t t) -> double_t { return 4.0 / (r * r); });
		std::vector<function2D> bI = { ([](double_t r, double_t z, double_t t) -> double_t { return 4.0; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		elliptic_test_engine(output_stream, tests_iterations_amount,
							 gen_r_min, gen_r_max, delims_r,
							 gen_z_min, gen_z_max, delims_z,
							 random_test_points_amount, test_u, right_side,
							 std::make_shared<std::vector<function2D>>(bI));
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::s_e_test_constant failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::s_e_test_linear_r(const std::string& file_name = "ScalarEllipticalLinearR.txt") {
}

void 
Tests::s_e_test_linear_z(const std::string& file_name = "ScalarEllipticalLinearZ.txt") {
}

void 
Tests::s_e_test_linear_r_z(const std::string& file_name = "ScalarEllipticalLinearR_Z.txt") {
}

void 
Tests::s_e_test_linear_rz(const std::string& file_name = "ScalarEllipticalLinearRZ.txt") {
}



void 
Tests::s_e_test_quadric_r(const std::string& file_name = "ScalarEllipticalQuadricR.txt") {
}

void 
Tests::s_e_test_quadric_z(const std::string& file_name = "ScalarEllipticalQuadricZ.txt") {
}

void 
Tests::s_e_test_quadric_r_z(const std::string& file_name = "ScalarEllipticalQuadricR_Z.txt") {
}

void 
Tests::s_e_test_quadric_r_z_1(const std::string& file_name = "ScalarEllipticalQuadricR_Z_1.txt") {
}

void
Tests::s_e_test_quadric_rz(const std::string& file_name = "ScalarEllipticalQuadricRZ.txt") {
}



void 
Tests::s_e_test_exponential_r(const std::string& file_name = "ScalarEllipticalExponentialR.txt") {
}

void 
Tests::s_e_test_exponential_z(const std::string& file_name = "ScalarEllipticalExponentialZ.txt") {
}

void 
Tests::s_e_test_exponential_r_z(const std::string& file_name = "ScalarEllipticalExponentialR_Z.txt") {
}

void 
Tests::s_e_test_exponential_r_z_1(const std::string& file_name = "ScalarEllipticalExponentialR_Z_1.txt") {
}

void 
Tests::s_e_test_exponential_rz(const std::string& file_name = "ScalarEllipticalExponentialRZ.txt") {
}



void 
Tests::s_e_test_trigonometric_r(const std::string& file_name = "ScalarEllipticalTrigonometricR.txt") {
}

void 
Tests::s_e_test_trigonometric_z(const std::string& file_name = "ScalarEllipticalTrigonometricZ.txt") {
}

void 
Tests::s_e_test_trigonometric_rz(const std::string& file_name = "ScalarEllipticalTrigonometricRZ.txt") {
}






void 
Tests::s_p_test_constant(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double_t gen_r_min = 1.0;
		const double_t gen_r_max = 5.0;
		size_t delims_r = 8;

		const double_t gen_z_min = 0.0;
		const double_t gen_z_max = 4.0;
		size_t delims_z = 8;

		const double_t gen_t_min = 0.0;
		const double_t gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u     = std::make_shared<function2D>([](double_t r, double_t z, double_t t) -> double_t { return 4.0; });
		auto right_side = std::make_shared<function2D>([](double_t r, double_t z, double_t t) -> double_t { return 4.0 / (r * r); });
		std::vector<function2D> bI = { ([](double_t r, double_t z, double_t t) -> double_t { return 4.0; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double_t r, double_t z, double_t t) -> double_t { return 4.0; });
		std::vector<double_t> times = { };
		
		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream, tests_iterations_amount,
							  gen_r_min, gen_r_max, delims_r,
							  gen_z_min, gen_z_max, delims_z,
							  random_test_points_amount, 
							  test_u, right_side,
							  std::make_shared<std::vector<function2D>>(bI),
							  gen_t_min, gen_t_max, delims_t, 
							  initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::s_p_test_constant failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}



void 
Tests::s_p_test_linear_t(const std::string& file_name = "ScalarParabolicLinearT.txt") {
}

void 
Tests::s_p_test_linear_rt(const std::string& file_name = "ScalarParabolicLinearRT.txt") {
}

void 
Tests::s_p_test_linear_rzt(const std::string& file_name = "ScalarParabolicLinearRZT.txt") {
}



void 
Tests::s_p_test_quadric_t(const std::string& file_name = "ScalarParabolicQuadricT.txt") {
}

void 
Tests::s_p_test_quadric_rt(const std::string& file_name = "ScalarParabolicQuadricRT.txt") {
}

void 
Tests::s_p_test_quadric_rzt(const std::string& file_name = "ScalarParabolicQuadricRZT.txt") {
}



void 
Tests::s_p_test_exponential_t(const std::string& file_name = "ScalarParabolicExponentialT.txt") {
}

void 
Tests::s_p_test_exponential_rt(const std::string& file_name = "ScalarParabolicExponentialRT.txt") {
}

void 
Tests::s_p_test_exponential_rzt(const std::string& file_name = "ScalarParabolicExponentialRZT.txt") {
}



void 
Tests::s_p_test_trigonometric_t(const std::string& file_name = "ScalarParabolicTrigonometricT.txt") {
}

void 
Tests::s_p_test_trigonometric_rt(const std::string& file_name = "ScalarParabolicTrigonometricRT.txt") {
}

void 
Tests::s_p_test_trigonometric_rzt(const std::string& file_name = "ScalarParabolicTrigonometricRZT.txt") {
}
#pragma endregion
