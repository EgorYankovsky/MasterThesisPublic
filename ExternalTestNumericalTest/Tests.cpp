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
Tests::approx_test(std::ostream& output_stream
				 , const size_t& tests_iterations_amount
				 , const double_t& gen_r_min, const double_t& gen_r_max, const size_t& delims_r
				 , const double_t& gen_z_min, const double_t& gen_z_max, const size_t& delims_z
				 , const size_t& random_test_points_amount
				 , const std::vector<std::shared_ptr<PointRZ>>& points) {
	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters r: " << delims_r << ". Delimeters z: " << delims_z << std::endl;
		decltype(auto) mesh_buffer = scalar_test_buffer_generator(gen_r_min, gen_r_max, delims_r,
																  gen_z_min, gen_z_max, delims_z);
		decltype(auto) mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();

		// Add couple of mesh points.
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
			, std::make_shared<std::vector<function2D>>(bI)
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
				decltype(auto) ans = test_u(points[j]->r, points[j]->z, 0.0);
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
}

void 
Tests::convergence_test() {

}

void
Tests::s_e_test_constant() {

	const size_t tests_iterations_amount = 5;
	std::vector<std::vector<double_t>> abs_diffs(tests_iterations_amount);

	const double_t gen_r_min = 1.0;
	const double_t gen_r_max = 5.0;
	size_t delims_r = 4;

	const double_t gen_z_min = 0.0;
	const double_t gen_z_max = 4.0;
	size_t delims_z = 4;
	
	// Random points generation.
	size_t random_test_points_amount = 5; for (size_t i(0); i < tests_iterations_amount; ++i) abs_diffs[i].resize(random_test_points_amount + 2);
	std::vector<std::shared_ptr<PointRZ>> points = {};
	generate_random_points(points, random_test_points_amount, gen_r_min, gen_r_max, gen_z_min, gen_z_max);

	// Equation parameters
	auto test_u = [](double_t r, double_t z, double_t t) -> double_t { return 4.0; };
	auto right_side = std::make_shared<function2D>([](double_t r, double_t z, double_t t) -> double_t { return 4.0 / (r * r); });
	std::vector<function2D> bI = { ([](double_t r, double_t z, double_t t) -> double_t { return 4.0; }) };
	
	// Set SLAE solver.
	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	decltype(auto) writing_path = _test_output_path + "ScalarEllipticalConstant.txt";

	std::ofstream fout(writing_path);
	//std::ostream& output_stream = std::cout;
	std::ostream& output_stream = fout;



	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters r: " << delims_r << ". Delimeters z: " << delims_z << std::endl;
		decltype(auto) mesh_buffer = scalar_test_buffer_generator(gen_r_min, gen_r_max, delims_r,
																  gen_z_min, gen_z_max, delims_z);
		decltype(auto) mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();

		// Add couple of mesh points.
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
			, std::make_shared<std::vector<function2D>>(bI)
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
				decltype(auto) ans = test_u(points[j]->r, points[j]->z, 0.0);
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
	for (size_t i(0); i < random_test_points_amount; ++i) {
		output_stream << std::setprecision(8) << std::scientific <<
			"R: " << points[i]->r << " Z: " << points[i]->z << " t: " << 0.0 << std::endl;
		for (size_t gg(0); gg < 60; ++gg) output_stream << "-"; output_stream << std::endl;
		print_template_line1<std::string, std::string>(output_stream, "k", "|U - Uh|", "D1 / D2", "Log(D1 / D2)");
		for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
			if (test_iter == 0)
			print_template_line1<size_t, double_t>(output_stream, i + 1, abs_diffs[i][test_iter], 0.0, INFINITE);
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
	fout.close();
}

void 
Tests::s_e_test_linear_r() {
}

void 
Tests::s_e_test_linear_z() {
}

void 
Tests::s_e_test_linear_r_z() {
}

void 
Tests::s_e_test_linear_rz() {
}



void 
Tests::s_e_test_quadric_r() {
}

void 
Tests::s_e_test_quadric_z() {
}

void 
Tests::s_e_test_quadric_r_z() {
}

void Tests::s_e_test_quadric_r_z_1() {
}

void
Tests::s_e_test_quadric_rz() {
}




void 
Tests::s_e_test_exponential_r() {
}

void 
Tests::s_e_test_exponential_z() {
}

void 
Tests::s_e_test_exponential_r_z() {
}

void 
Tests::s_e_test_exponential_r_z_1() {
}

void 
Tests::s_e_test_exponential_rz() {
}





void 
Tests::s_e_test_trigonometric_r() {
}

void 
Tests::s_e_test_trigonometric_z() {
}

void 
Tests::s_e_test_trigonometric_rz() {
}






void 
Tests::s_p_test_constant() {
}

void 
Tests::s_p_test_linear_t() {
}

void 
Tests::s_p_test_linear_rt() {
}


void 
Tests::s_p_test_linear_rzt() {
}

void 
Tests::s_p_test_quadric_t() {
}

void 
Tests::s_p_test_quadric_rt() {
}

void 
Tests::s_p_test_quadric_rzt() {
}





void 
Tests::s_p_test_exponential_t() {
}

void 
Tests::s_p_test_exponential_rt() {
}

void 
Tests::s_p_test_exponential_rzt() {
}




void 
Tests::s_p_test_trigonometric_t() {
}

void 
Tests::s_p_test_trigonometric_rt() {
}

void 
Tests::s_p_test_trigonometric_rzt() {
}
#pragma endregion
