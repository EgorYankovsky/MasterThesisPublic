#include "TestsHeader.h"


auto 
Tests::get_solution_at_point(std::shared_ptr<ISpaceMesh> mesh
						   , std::shared_ptr<INumericalMethod> num_test
						   , std::shared_ptr<IPoint> point
						   , const double& t) -> std::shared_ptr<IPoint> {

	//decltype(auto) p_indexes = mesh->get_points_indexes(point);
	decltype(auto) e_indexes = mesh->get_edges_indexes(point);
	decltype(auto) sln = num_test->get_solution();
	std::vector<double> q{};
	std::vector<Edge> selected_edges{};
	for (const auto& indx : e_indexes) q.push_back(sln[0](indx)); // Warning! Just first time layer.
	for (const auto& indx : e_indexes) selected_edges.push_back(mesh->edge(indx));
	std::vector<std::shared_ptr<IPoint>> selected_points
	{
		 mesh->point(selected_edges[0].p1_index),  mesh->point(selected_edges[0].p2_index),
		 mesh->point(selected_edges[3].p1_index),  mesh->point(selected_edges[3].p2_index),
		 mesh->point(selected_edges[8].p1_index),  mesh->point(selected_edges[8].p2_index),
		 mesh->point(selected_edges[11].p1_index), mesh->point(selected_edges[11].p2_index),
	};
	decltype(auto) elem = mesh->get_element_at(point);
	decltype(auto) ans = elem->count_vector(q, selected_points, point);
	//std::cout << std::scientific << std::setprecision(15) << ans[0] << " " << ans[1] << " " << ans[2] << std::endl;
	return std::make_shared<PointXYZ>(ans[0], ans[1], ans[2]);
}

auto 
Tests::get_solution_at_point1(std::shared_ptr<ISpaceMesh> mesh
						   , std::shared_ptr<TimeMesh> time_mesh
						   , std::shared_ptr<INumericalMethod> num_test
						   , std::shared_ptr<IPoint> point
						   , const double& t) -> std::shared_ptr<IPoint> {

	std::array<size_t, 3> sln_indexes = time_mesh->get_indexes(t);



	//decltype(auto) p_indexes = mesh->get_points_indexes(point);
	decltype(auto) e_indexes = mesh->get_edges_indexes(point);
	decltype(auto) sln = num_test->get_solution();
	//std::vector<double> q{};
	std::vector<Edge> selected_edges{};
	//for (const auto& indx : e_indexes) q.push_back(sln[0](indx)); // Warning! Just first time layer.
	for (const auto& indx : e_indexes) selected_edges.push_back(mesh->edge(indx));
	std::vector<std::shared_ptr<IPoint>> selected_points
	{
		 mesh->point(selected_edges[0].p1_index),  mesh->point(selected_edges[0].p2_index),
		 mesh->point(selected_edges[3].p1_index),  mesh->point(selected_edges[3].p2_index),
		 mesh->point(selected_edges[8].p1_index),  mesh->point(selected_edges[8].p2_index),
		 mesh->point(selected_edges[11].p1_index), mesh->point(selected_edges[11].p2_index),
	};

	// Calculate u^j
	std::vector<double> q{};
	for (const auto& indx : e_indexes) q.push_back(sln[sln_indexes[2]](indx));
	//q = { q[0], q[3], q[8], q[11],
	//	  q[1], q[2], q[9], q[10],
	//	  q[4], q[5], q[6], q[7] };
	double t_j = time_mesh->times()[sln_indexes[2]];
	decltype(auto) elem = mesh->get_element_at(point);
	decltype(auto) ans_j = elem->count_vector(q, selected_points, point);


	// Calculate u^{j - 1}
	q = {};
	sln_indexes = time_mesh->get_indexes(t);
	for (const auto& indx : e_indexes) q.push_back(sln[sln_indexes[1]](indx));
	//q = { q[0], q[3], q[8], q[11],
	//	  q[1], q[2], q[9], q[10],
	//	  q[4], q[5], q[6], q[7] };
	double t_j_1 = time_mesh->times()[sln_indexes[1]];
	decltype(auto) ans_j_1 = elem->count_vector(q, selected_points, point);


	// Calculate u^{j - 2}
	q = {};
	sln_indexes = time_mesh->get_indexes(t);
	for (const auto& indx : e_indexes) q.push_back(sln[sln_indexes[0]](indx));
	//q = { q[0], q[3], q[8], q[11],
	//	  q[1], q[2], q[9], q[10],
	//	  q[4], q[5], q[6], q[7] };
	double t_j_2 = time_mesh->times()[sln_indexes[0]];
	decltype(auto) ans_j_2 = elem->count_vector(q, selected_points, point);

	double eta2 =  ((t - t_j_1) * (t - t_j))   / ((t_j_1 - t_j_2) * (t_j - t_j_2));
	double eta1 = -((t - t_j_2) * (t - t_j))   / ((t_j_1 - t_j_2) * (t_j - t_j_1));
	double eta0 =  ((t - t_j_2) * (t - t_j_1)) / ((t_j - t_j_2)   * (t_j - t_j_1));



	std::array<double, 3> num_sln
	{
		eta2 * ans_j_2[0] + eta1 * ans_j_1[0] + eta0 * ans_j[0],
		eta2 * ans_j_2[1] + eta1 * ans_j_1[1] + eta0 * ans_j[1],
		eta2 * ans_j_2[2] + eta1 * ans_j_1[2] + eta0 * ans_j[2],
	};

	std::cout << std::scientific << std::setprecision(15) << num_sln[0] << " " << num_sln[1] << " " << num_sln[2] << std::endl;
	return std::make_shared<PointXYZ>(num_sln[0], num_sln[1], num_sln[2]);
}



#pragma region ScalarTests

auto
Tests::scalar_test_buffer_generator(const double& gen_r_min, const double& gen_r_max
							      , const size_t& delims_r
							      , const double& gen_z_min, const double& gen_z_max
							      , const size_t& delims_z) -> std::shared_ptr<SimpleCylindrical2DBuffer>{

	decltype(auto) mesh_buffer = std::make_shared<SimpleCylindrical2DBuffer>(
		std::vector<double> {gen_r_min, gen_r_max},									// r
		std::vector<std::pair<size_t, double>> { {delims_r, 1.0}, },					// r delim
		std::vector<double> {gen_z_min, gen_z_max},									// z
		std::vector<std::pair<size_t, double>> { {delims_z, 1.0}},					// z delim
		1,																				// unique areas amount
		std::vector<field2D>{															// areas description
			{{0, 1, 0, 1}, { 1.0, 1.0, 1.0 }}},
		4,																				// unique borders amount
		std::vector<std::array<size_t, 6>>{
		std::array<size_t, 6>{ 1, 1, 0, 1, 0, 0 },										// borders description
			std::array<size_t, 6>{ 1, 1, 0, 1, 1, 1 },
			std::array<size_t, 6>{ 1, 1, 0, 0, 0, 1 },
			std::array<size_t, 6>{ 1, 1, 1, 1, 0, 1 }, }
	);
	return mesh_buffer;
}

auto 
Tests::time_buffer_generator(const double& gen_t_min, const double& gen_t_max, const size_t& delims_t) -> std::shared_ptr<TimeBuffer> {
	decltype(auto) time_buffer = std::make_shared<TimeBuffer>(
		std::vector<double> {gen_t_min, gen_t_max},
		std::vector<std::pair<size_t, double>> {{delims_t, 1.0}},
		TimeScheme::Implicit,
		2);
	return time_buffer;
}



void
Tests::generate_random_points(std::vector<std::shared_ptr<PointRZ>>& points
							, const size_t& random_test_points_amount
							, const double& r_min, const double& r_max
							, const double& z_min, const double& z_max) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist_r(r_min, r_max);
	std::uniform_real_distribution<double> dist_z(z_min, z_max);
	for (size_t i(0); i < random_test_points_amount; ++i)
		points.push_back(std::make_shared<PointRZ>(dist_r(gen), dist_z(gen)));
}

void
Tests::generate_random_points(std::vector<std::shared_ptr<PointRZ>>& points
							, std::vector<double>& points_times
							, const size_t& random_test_points_amount
							, const double& r_min, const double& r_max
							, const double& z_min, const double& z_max
							, const double& t_min, const double& t_max) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist_r(r_min, r_max);
	std::uniform_real_distribution<double> dist_z(z_min, z_max);
	std::uniform_real_distribution<double> dist_t(t_min, t_max);
	for (size_t i(0); i < random_test_points_amount; ++i) {
		points.push_back(std::make_shared<PointRZ>(dist_r(gen), dist_z(gen)));
		points_times.push_back(dist_t(gen));
	}
}




void
Tests::elliptic_test_engine(std::ostream& output_stream
						  , const size_t& tests_iterations_amount
						  , const double& gen_r_min, const double& gen_r_max, size_t& delims_r
                          , const double& gen_z_min, const double& gen_z_max, size_t& delims_z
						  , const size_t& random_test_points_amount
						  , std::shared_ptr<function2D> test_u
						  , std::shared_ptr<function2D> right_side
						  , std::shared_ptr<std::vector<function2D>> BI) {

	std::vector<std::vector<double>> abs_diffs(tests_iterations_amount);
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
			print_latex_template_line<std::string>(output_stream, "R", "Z", "t", "U", "Uh", "|U - Uh|", "|U - Uh|/U");
			for (size_t j(0); j < points.size(); ++j) {
				decltype(auto) ans = test_u->operator()(points[j]->r, points[j]->z, 0.0);
				decltype(auto) points_indexes = mesh->get_points_indexes(points[j]);
				std::vector<double> q{};
				std::vector<std::shared_ptr<IPoint>> selected_points{};
				for (const auto& indx : points_indexes) q.push_back(sln[i](indx));
				for (const auto& indx : points_indexes) selected_points.push_back(mesh->point(indx));
				decltype(auto) ans_numeric = BasisFunctions::q4(q, selected_points, points[j]->r, points[j]->z);
				decltype(auto) abs_diff_curr = abs(ans - ans_numeric);
				decltype(auto) rel_diff_curr = abs((ans - ans_numeric) / ans);
				print_latex_template_line<double>(output_stream, points[j]->r, points[j]->z, 0.0,
					ans, ans_numeric, abs_diff_curr, rel_diff_curr);
				abs_diffs[test_iter][j] = abs_diff_curr;
			}
			output_stream << std::endl << std::endl;
		}
		delims_r *= 2; delims_z *= 2;
	}

	// Convergence test
	output_stream << "Convergence tests." << std::endl;
	for (size_t i(0); i < points.size(); ++i) {
		output_stream << std::setprecision(8) << std::scientific <<
			"R: " << points[i]->r << " Z: " << points[i]->z << " t: " << 0.0 << std::endl;
		for (size_t gg(0); gg < 60; ++gg) output_stream << "-"; output_stream << std::endl;
		print_latex_template_line1<std::string, std::string>(output_stream, "k", "|U - Uh|", "D1 / D2", "Log(D1 / D2)");
		for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
			if (test_iter == 0)
				print_latex_template_line1<size_t, double>(output_stream, 1, abs_diffs[test_iter][i], 0.0, INFINITE);
			else {
				double kek(0.0);
				try {
					kek = abs_diffs[test_iter - 1][i] / abs_diffs[test_iter][i];
				}
				catch (const std::exception&) {
					kek = INFINITE;
				}
				print_latex_template_line1<size_t, double>(output_stream, pow(2, test_iter), abs_diffs[test_iter][i], kek, log2(kek));
			}
		}
		output_stream << std::endl << std::endl << std::endl;
	}
}

void
Tests::parabolic_test_engine(std::ostream& output_stream
						   , const size_t& tests_iterations_amount
						   , const double& gen_r_min, const double& gen_r_max, size_t& delims_r
						   , const double& gen_z_min, const double& gen_z_max, size_t& delims_z
						   , const size_t& random_test_points_amount
						   , std::shared_ptr<function2D> test_u
						   , std::shared_ptr<function2D> right_side
						   , std::shared_ptr<std::vector<function2D>> BI
						   , const double& gen_t_min, const double& gen_t_max, size_t& delims_t
						   , std::shared_ptr<function2D> initial_condition) {
	
	std::vector<std::vector<double>> abs_diffs(tests_iterations_amount);

	
	// (1) Set random points generation.
	for (size_t i(0); i < tests_iterations_amount; ++i) abs_diffs[i].resize(random_test_points_amount + 2);
	std::vector<std::shared_ptr<PointRZ>> points = {};
	std::vector<double> points_times = {};
	generate_random_points(points, points_times
						 , random_test_points_amount
						 , gen_r_min, gen_r_max
						 , gen_z_min, gen_z_max
						 , gen_t_min, gen_t_max);

	// (2) Set time parameters
	decltype(auto) time_scheme = std::make_shared<ImplicitTimeScheme>(ImplicitTimeScheme::create(2));

	// (3) Set SLAE solver.
	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters r: " << delims_r << ". Delimeters z: " << delims_z << ". Delimeters t:" << delims_t << std::endl;
		decltype(auto) mesh_buffer = scalar_test_buffer_generator(gen_r_min, gen_r_max, delims_r,
																  gen_z_min, gen_z_max, delims_z);
		decltype(auto) mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();
		
		decltype(auto) time_buffer = time_buffer_generator(gen_t_min, gen_t_max, delims_t);
		decltype(auto) time_generator = std::make_shared<TimeMeshGenerator>(*time_buffer);
		decltype(auto) time_mesh = time_generator->generate();
		
		// Add couple of mesh points to test points.
		if (points.size() == random_test_points_amount) {
			std::random_device rd;
			std::mt19937 gen_int(rd());
			std::uniform_int_distribution<int> dist_ind(0, mesh->points().size() - 1);
			decltype(auto) p1 = std::dynamic_pointer_cast<PointRZ>(mesh->point(dist_ind(rd))); points.push_back(p1);
			decltype(auto) p2 = std::dynamic_pointer_cast<PointRZ>(mesh->point(dist_ind(rd))); points.push_back(p2);
			std::uniform_real_distribution<double> dist_t(gen_t_min, gen_t_max);
			points_times.push_back(dist_t(gen_int));
			points_times.push_back(dist_t(gen_int));

		}

		decltype(auto) num_fem_solver = FEM::create(
			mesh
			, right_side
			, BI
			, nullptr_t()
			, nullptr_t()
			, time_scheme
			, initial_condition
			, time_mesh);

		num_fem_solver.set_solver(slvr);
		num_fem_solver.solve();
		decltype(auto) sln = num_fem_solver.get_solution();


		for (size_t gg(0); gg < 120; ++gg) output_stream << "-"; output_stream << std::endl;
		print_latex_template_line<std::string>(output_stream, "R", "Z", "t", "U", "Uh", "|U - Uh|", "|U - Uh|/U");
		for (size_t pnt_indx(0); pnt_indx < points.size(); ++pnt_indx) {
			// Find necessary solution indexes.
			decltype(auto) ans = test_u->operator()(points[pnt_indx]->r, points[pnt_indx]->z, points_times[pnt_indx]);
			std::array<size_t, 3> sln_indexes = time_mesh->get_indexes(points_times[pnt_indx]);
			decltype(auto) points_indexes = mesh->get_points_indexes(points[pnt_indx]);

			std::vector<std::shared_ptr<IPoint>> selected_points{};
			for (const auto& indx : points_indexes) selected_points.push_back(mesh->point(indx));

			double ti = points_times[pnt_indx];

			// Calculate u^j
			std::vector<double> q{};
			for (const auto& indx : points_indexes) q.push_back(sln[sln_indexes[2]](indx));
			double t_j = time_mesh->times()[sln_indexes[2]];
			decltype(auto) ans_numeric_j = BasisFunctions::q4(q, selected_points, points[pnt_indx]->r, points[pnt_indx]->z);

			// Calculate u^{j - 1}
			q = {};
			sln_indexes = time_mesh->get_indexes(points_times[pnt_indx]);
			for (const auto& indx : points_indexes) q.push_back(sln[sln_indexes[1]](indx));
			double t_j_1 = time_mesh->times()[sln_indexes[1]];
			decltype(auto) ans_numeric_j_1 = BasisFunctions::q4(q, selected_points, points[pnt_indx]->r, points[pnt_indx]->z);

			// Calculate u^{j - 2}
			q = {};
			sln_indexes = time_mesh->get_indexes(points_times[pnt_indx]);
			for (const auto& indx : points_indexes) q.push_back(sln[sln_indexes[0]](indx));
			double t_j_2 = time_mesh->times()[sln_indexes[0]];
			decltype(auto) ans_numeric_j_2 = BasisFunctions::q4(q, selected_points, points[pnt_indx]->r, points[pnt_indx]->z);

			double eta2 = ((ti - t_j_1) * (ti - t_j)) / ((t_j_1 - t_j_2) * (t_j - t_j_2));
			double eta1 = -((ti - t_j_2) * (ti - t_j)) / ((t_j_1 - t_j_2) * (t_j - t_j_1));
			double eta0 = ((ti - t_j_2) * (ti - t_j_1)) / ((t_j - t_j_2) * (t_j - t_j_1));



			double num_sln = eta2 * ans_numeric_j_2 + eta1 * ans_numeric_j_1 + eta0 * ans_numeric_j;

			decltype(auto) abs_diff_curr = abs(ans - num_sln);
			decltype(auto) rel_diff_curr = abs((ans - num_sln) / ans);
			print_latex_template_line<double>(output_stream, points[pnt_indx]->r, points[pnt_indx]->z, points_times[pnt_indx], ans, num_sln, abs_diff_curr, rel_diff_curr);

			abs_diffs[test_iter][pnt_indx] = abs_diff_curr;

		}
		output_stream << std::endl << std::endl;
		delims_t *= 2;
	}

	// Convergence test
	output_stream << "Convergence tests." << std::endl;
	for (size_t i(0); i < points.size(); ++i) {
		
		output_stream << std::setprecision(8) << std::scientific <<
			"R: " << points[i]->r << " Z: " << points[i]->z << " t: " << points_times[i] << std::endl;
		for (size_t gg(0); gg < 60; ++gg) output_stream << "-"; output_stream << std::endl;
		print_latex_template_line1<std::string, std::string>(output_stream, "k", "|U - Uh|", "D1 / D2", "Log(D1 / D2)");
		
		for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
			if (test_iter == 0)
				print_latex_template_line1<size_t, double>(output_stream, 1, abs_diffs[test_iter][i], 0.0, INFINITE);
			else {
				double kek(0.0);
				try {
					kek = abs_diffs[test_iter - 1][i] / abs_diffs[test_iter][i];
				}
				catch (const std::exception&) {
					kek = INFINITE;
				}
				print_latex_template_line1<size_t, double>(output_stream, pow(2, test_iter), abs_diffs[test_iter][i], kek, log2(kek));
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
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u     = std::make_shared<function2D>([](double r, double z, double t) -> double { return 4.0; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return 4.0 / (r * r); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return 4.0; }) };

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
Tests::s_e_test_linear_r(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return 0.0; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r; }) };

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
Tests::s_e_test_linear_z(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return z; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return z / (r * r); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return z; }) };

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
Tests::s_e_test_linear_r_z(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r+z; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return z / (r * r); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r+z; }) };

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
Tests::s_e_test_linear_rz(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return 0.0; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r * z; }) };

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
Tests::s_e_test_quadric_r(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * r; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -3.0; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r * r; }) };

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
Tests::s_e_test_quadric_z(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return z * z; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -2.0 + (z*z/(r*r)); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return z * z; }) };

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
Tests::s_e_test_quadric_r_z(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * r + z * z; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -5.0 + (z * z / (r * r)); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r * r + z * z; }) };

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
Tests::s_e_test_quadric_r_z_1(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return (r + z) * (r + z); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -5.0 + (z * z / (r * r)); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return (r + z) * (r + z); }) };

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
Tests::s_e_test_quadric_rz(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*z*r*z; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -2.0 * r * r - 3.0 * z * z; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r * z * r * z; }) };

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
Tests::s_e_test_exponential_r(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return exp(r); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -exp(r)/(r*r) * (r*r +r - 1); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return exp(r); }) };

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
Tests::s_e_test_exponential_z(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return exp(z); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -exp(z) / (r * r) * (r * r - 1); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return exp(z); }) };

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
Tests::s_e_test_exponential_r_z(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return exp(r) + exp(z); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -exp(r) / (r * r) * (r * r + r - 1) - exp(z) / (r * r) * (r * r - 1); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return exp(r) + exp(z); }) };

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
Tests::s_e_test_exponential_r_z_1(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return exp(r + z); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -exp(r + z) / (r * r) * (2*r * r + r - 1); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return exp(r+z); }) };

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
Tests::s_e_test_exponential_rz(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return exp(r * z); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -exp(r * z) / (r * r) * (r * r * r * r + r * r * z * z + r*z - 1); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return exp(r * z); }) };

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
Tests::s_e_test_trigonometric_r(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return sin(r); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return -1/(r * r) * (r * cos(r) - r*r*sin(r) - sin(r)); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return sin(r); }) };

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
Tests::s_e_test_trigonometric_z(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return sin(z); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return sin(z)/(r*r) * (r*r + 1); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return sin(z); }) };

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
Tests::s_e_test_trigonometric_rz(const std::string& file_name) {
	try {

		// (0) Set test parameters.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;	const double gen_r_max = 5.0; size_t delims_r = 4;

		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return sin(r*z); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return 1/(r*r) * (-r*z*(cos(r*z) - r * z * sin(r*z)) + r * r * r * r * sin(r*z) + sin(r*z)); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return sin(r*z); }) };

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
Tests::s_p_test_constant(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u     = std::make_shared<function2D>([](double r, double z, double t) -> double { return 4.0; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return 4.0 / (r * r); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return 4.0; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return 4.0; });
		std::vector<double> times = { };
		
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
Tests::s_p_test_linear_t(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return t; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return t / (r * r) + 1; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return t; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return t; });
		std::vector<double> times = { };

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
Tests::s_p_test_linear_rt(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*t; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return r; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r*t; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*t; });
		std::vector<double> times = { };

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
Tests::s_p_test_linear_rzt(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z* t; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*z; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r *z* t; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r *z* t; });
		std::vector<double> times = { };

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
Tests::s_p_test_quadric_t(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return t * t; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return t * t/(r*r) + 2*t; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return t * t; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return t * t; });
		std::vector<double> times = { };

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
Tests::s_p_test_quadric_rt(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*t * t; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return 2 * r * t; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r*t * t; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*t * t; });
		std::vector<double> times = { };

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
Tests::s_p_test_quadric_rzt(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z * t * t; });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return 2 * r * z * t; });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r * z * t * t; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z * t * t; });
		std::vector<double> times = { };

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
Tests::s_p_test_exponential_t(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return exp(t); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return exp(t)/(r*r) * (1+r*r); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return exp(t); }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return exp(t); });
		std::vector<double> times = { };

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
Tests::s_p_test_exponential_rt(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * exp(t); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * exp(t); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r * exp(t); }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * exp(t); });
		std::vector<double> times = { };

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
Tests::s_p_test_exponential_rzt(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z * exp(t); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z * exp(t); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r * z * exp(t); }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z * exp(t); });
		std::vector<double> times = { };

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
Tests::s_p_test_trigonometric_t(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return sin(t); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return sin(t)/(r*r) + cos(t); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return sin(t); }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return sin(t); });
		std::vector<double> times = { };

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
Tests::s_p_test_trigonometric_rt(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*sin(t); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*cos(t); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r*sin(t); }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r*sin(t); });
		std::vector<double> times = { };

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
Tests::s_p_test_trigonometric_rzt(const std::string& file_name) {
	try {

		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_r_min = 1.0;
		const double gen_r_max = 5.0;
		size_t delims_r = 8;

		const double gen_z_min = 0.0;
		const double gen_z_max = 4.0;
		size_t delims_z = 8;

		const double gen_t_min = 0.0;
		const double gen_t_max = 10.0;
		size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z * sin(t); });
		auto right_side = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z * cos(t); });
		std::vector<function2D> bI = { ([](double r, double z, double t) -> double { return r * z * sin(t); }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function2D>([](double r, double z, double t) -> double { return r * z * sin(t); });
		std::vector<double> times = { };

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
#pragma endregion


#pragma region VectorTests

void
Tests::generate_random_points(std::vector<std::shared_ptr<PointXYZ>>& points
							, const size_t& random_test_points_amount
							, const double& x_min, const double& x_max
							, const double& y_min, const double& y_max
							, const double& z_min, const double& z_max) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist_x(x_min, x_max);
	std::uniform_real_distribution<double> dist_y(y_min, y_max);
	std::uniform_real_distribution<double> dist_z(z_min, z_max);
	for (size_t i(0); i < random_test_points_amount; ++i)
		points.push_back(std::make_shared<PointXYZ>(dist_x(gen), dist_y(gen), dist_z(gen)));
}

void
Tests::generate_random_points(std::vector<std::shared_ptr<PointXYZ>>& points
							, std::vector<double>& points_times
							, const size_t& random_test_points_amount
							, const double& x_min, const double& x_max
							, const double& y_min, const double& y_max
							, const double& z_min, const double& z_max
							, const double& t_min, const double& t_max) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist_x(x_min, x_max);
	std::uniform_real_distribution<double> dist_y(y_min, y_max);
	std::uniform_real_distribution<double> dist_z(z_min, z_max);
	std::uniform_real_distribution<double> dist_t(t_min, t_max);
	for (size_t i(0); i < random_test_points_amount; ++i) {
		points.push_back(std::make_shared<PointXYZ>(dist_x(gen), dist_y(gen), dist_z(gen)));
		points_times.push_back(dist_t(gen));
	}
}

auto 
Tests::vector_test_buffer_generator(const double& gen_x_min, const double& gen_x_max, const size_t& delims_x
								  , const double& gen_y_min, const double& gen_y_max, const size_t& delims_y
								  , const double& gen_z_min, const double& gen_z_max, const size_t& delims_z) -> std::shared_ptr<SimpleCartesian3DBuffer> {
	decltype(auto) mesh_buffer = std::make_shared<SimpleCartesian3DBuffer>(
		std::vector<double> {gen_x_min, gen_x_max},								// x
		std::vector<std::pair<size_t, double>> { {delims_x, 1.0}, },			// x delim
		std::vector<double> {gen_y_min, gen_y_max},								// y
		std::vector<std::pair<size_t, double>> { {delims_y, 1.0}, },			// y delim
		std::vector<double> {gen_z_min, gen_z_max},								// z
		std::vector<std::pair<size_t, double>> { {delims_z, 1.0}},				// z delim
		1,																		// unique areas amount
		std::vector<field3D>{													// areas descript
			{{0, 1, 0, 1, 0, 1}, { 1.0, 1.0, 1.0 }}},
		6,																		// unique borders amount
		std::vector<std::array<size_t, 8>>{
		std::array<size_t, 8>{ 1, 1, 0, 1, 0, 1, 0, 0 },						// borders descript
		std::array<size_t, 8>{ 1, 1, 0, 1, 0, 1, 1, 1 },
		std::array<size_t, 8>{ 1, 1, 0, 1, 0, 0, 0, 1 },
		std::array<size_t, 8>{ 1, 1, 0, 1, 1, 1, 0, 1 },
		std::array<size_t, 8>{ 1, 1, 0, 0, 0, 1, 0, 1 },
		std::array<size_t, 8>{ 1, 1, 1, 1, 0, 1, 0, 1 }, }
	);
	return mesh_buffer;
}


void 
Tests::elliptic_test_engine(std::ostream& output_stream, const size_t& tests_iterations_amount
						  , const double& gen_x_min, const double& gen_x_max, size_t& delims_x
						  , const double& gen_y_min, const double& gen_y_max, size_t& delims_y
						  , const double& gen_z_min, const double& gen_z_max, size_t& delims_z
						  , const size_t& random_test_points_amount
						  , std::shared_ptr<function3D> test_u, std::shared_ptr<function3D> right_side
						  , std::shared_ptr<std::vector<function3D>> BI) {
	
	// Initialize matrix of absolute differences.
	std::vector<std::vector<std::array<double, 3>>> abs_diffs(tests_iterations_amount);
	for (size_t i(0); i < tests_iterations_amount; ++i) abs_diffs[i].resize(random_test_points_amount + 2);

	std::vector<std::shared_ptr<PointXYZ>> points = {};
	generate_random_points(points, random_test_points_amount,
						   gen_x_min, gen_x_max, 
						   gen_y_min, gen_y_max, 
						   gen_z_min, gen_z_max);

	// Set Solver.
	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters x: " << delims_x << ". Delimeters y: " << delims_y << ". Delimeters z: " << delims_z << std::endl;

		// Mesh generation.
		decltype(auto) mesh_buffer = vector_test_buffer_generator(gen_x_min, gen_x_max, delims_x,
																  gen_y_min, gen_y_max, delims_y,
																  gen_z_min, gen_z_max, delims_z);
		decltype(auto) mesh_generator = std::make_shared<SimpleCartesian3DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();


		// Add couple of mesh points to test points.
		if (points.size() == random_test_points_amount) {
			std::random_device rd;
			std::mt19937 gen_int(rd());
			std::uniform_int_distribution<int> dist_ind(0, mesh->points().size() - 1);
			decltype(auto) p1 = std::dynamic_pointer_cast<PointXYZ>(mesh->point(dist_ind(rd))); points.push_back(p1);
			decltype(auto) p2 = std::dynamic_pointer_cast<PointXYZ>(mesh->point(dist_ind(rd))); points.push_back(p2);
		}


		// Set numerical solver.
		decltype(auto) num_fem_solver = VectorFEM::create(mesh
														, right_side, BI
														, nullptr_t(), nullptr_t());

		num_fem_solver.set_solver(slvr);
		num_fem_solver.solve();
		decltype(auto) sln = num_fem_solver.get_solution();

		for (size_t i(0); i < sln.size(); ++i) {
			output_stream << "Solution index: " << i << std::endl;
			for (size_t gg(0); gg < 120; ++gg) output_stream << "-"; output_stream << std::endl;
			print_latex_template_line<std::string>(output_stream, "R", "Z", "t", "U", "Uh", "|U - Uh|", "|U - Uh|/U");
			for (size_t j(0); j < points.size(); ++j) {
				decltype(auto) ans = test_u->operator()(points[j]->x, points[j]->y, points[j]->z, 0.0);
				decltype(auto) edges_indexes = mesh->get_edges_indexes(points[j]);

				std::vector<double> q{};
				std::vector<Edge> selected_edges{ };
				for (const auto& indx : edges_indexes) q.push_back(sln[i](indx));
				for (const auto& indx : edges_indexes) selected_edges.push_back(mesh->edge(indx));
				
				q = { q[0], q[3], q[8], q[11],
					  q[1], q[2], q[9], q[10],
					  q[4], q[5], q[6], q[7] };

				std::vector<std::shared_ptr<IPoint>> selected_points
				{ 
					 mesh->point(selected_edges[0].p1_index),  mesh->point(selected_edges[0].p2_index), 
					 mesh->point(selected_edges[3].p1_index),  mesh->point(selected_edges[3].p2_index), 
					 mesh->point(selected_edges[8].p1_index),  mesh->point(selected_edges[8].p2_index), 
					 mesh->point(selected_edges[11].p1_index), mesh->point(selected_edges[11].p2_index), 
				};

				decltype(auto) ans_numeric = BasisFunctions::q12(q, selected_points, points[j]->x, points[j]->y, points[j]->z);
				decltype(auto) abs_diff_curr = std::vector<double>
				{ 
					abs(ans[0] - ans_numeric[0]),
					abs(ans[1] - ans_numeric[1]),
					abs(ans[2] - ans_numeric[2]),
				};
				
				decltype(auto) rel_diff_curr = std::vector<double>
				{ 
					abs((ans[0] - ans_numeric[0]) / ans[0]),
					abs((ans[1] - ans_numeric[1]) / ans[1]),
					abs((ans[2] - ans_numeric[2]) / ans[2]),
				};

				print_latex_template_line<double>(output_stream, 
					points[j]->x, points[j]->y, points[j]->z, 0.0,
					ans[0], ans[1], ans[2], 
					ans_numeric[0], ans_numeric[1], ans_numeric[2],
					abs_diff_curr[0], abs_diff_curr[1], abs_diff_curr[2],
					rel_diff_curr[0], rel_diff_curr[1], rel_diff_curr[2]);

				abs_diffs[test_iter][j][0] = abs_diff_curr[0];
				abs_diffs[test_iter][j][1] = abs_diff_curr[1];
				abs_diffs[test_iter][j][2] = abs_diff_curr[2];
			}
			output_stream << std::endl << std::endl;
		}
		delims_x *= 2; delims_y *= 2; delims_z *= 2;
	}

	// Convergence test
	output_stream << "Convergence tests." << std::endl;
	for (size_t i(0); i < points.size(); ++i) {
		output_stream << std::setprecision(8) << std::scientific <<
			"X: " << points[i]->x << " Y: " << points[i]->y << " Z: " << points[i]->z << " t: " << 0.0 << std::endl;
		for (size_t gg(0); gg < 60; ++gg) output_stream << "-"; output_stream << std::endl;
		print_latex_template_line1<std::string, std::string>(output_stream, "k", "|U - Uh|", "D1 / D2", "Log(D1 / D2)");
		for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
			if (test_iter == 0)
				print_latex_template_line1<size_t, double>(output_stream, 1, 
															 abs_diffs[test_iter][i][0], abs_diffs[test_iter][i][1], abs_diffs[test_iter][i][2],
															 0.0, 0.0, 0.0,
															 INFINITE, INFINITE, INFINITE);
			else {
				double kek0(0.0);
				double kek1(0.0);
				double kek2(0.0);
				try {
					kek0 = abs_diffs[test_iter - 1][i][0] / abs_diffs[test_iter][i][0];
					kek1 = abs_diffs[test_iter - 1][i][1] / abs_diffs[test_iter][i][1];
					kek2 = abs_diffs[test_iter - 1][i][2] / abs_diffs[test_iter][i][2];
				}
				catch (const std::exception&) {
					kek0 = INFINITE;
					kek1 = INFINITE;
					kek2 = INFINITE;
				}
				print_latex_template_line1<size_t, double>(output_stream, pow(2, test_iter),
															 abs_diffs[test_iter][i][0], abs_diffs[test_iter][i][1], abs_diffs[test_iter][i][2],
															 kek0, kek1, kek2,
															 log2(kek0), log2(kek1), log2(kek2));
			}
		}
		output_stream << std::endl << std::endl << std::endl;
	}


}

void 
Tests::parabolic_test_engine(std::ostream& output_stream, const size_t& tests_iterations_amount
						   , const double& gen_x_min, const double& gen_x_max, size_t& delims_x
						   , const double& gen_y_min, const double& gen_y_max, size_t& delims_y
						   , const double& gen_z_min, const double& gen_z_max, size_t& delims_z
						   , const size_t& random_test_points_amount
						   , std::shared_ptr<function3D> test_u, std::shared_ptr<function3D> right_side
						   , std::shared_ptr<std::vector<function3D>> BI
						   , const double& gen_t_min, const double& gen_t_max, size_t& delims_t
						   , std::shared_ptr<function3D> initial_condition) {

	// Initialize matrix of absolute differences.
	std::vector<std::vector<std::array<double, 3>>> abs_diffs(tests_iterations_amount);
	for (size_t i(0); i < tests_iterations_amount; ++i) abs_diffs[i].resize(random_test_points_amount + 2);

	// Generate random points.
	std::vector<std::shared_ptr<PointXYZ>> points = {};
	std::vector<double> points_times = {};
	generate_random_points(points, points_times,
						   random_test_points_amount,
						   gen_x_min, gen_x_max,
						   gen_y_min, gen_y_max,
						   gen_z_min, gen_z_max,
						   gen_t_min, gen_t_max);

	// Set time parameters.
	decltype(auto) time_scheme = std::make_shared<ImplicitTimeScheme>(ImplicitTimeScheme::create(2));

	// Set SLAE solver.
	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters x: " << delims_x 
					  << ". Delimeters y: " << delims_y 
					  << ". Delimeters z: " << delims_z 
					  << ". Delimeters t:" << delims_t << std::endl;

		decltype(auto) mesh_buffer = vector_test_buffer_generator(
			gen_x_min, gen_x_max, delims_x,
			gen_y_min, gen_y_max, delims_y,
			gen_z_min, gen_z_max, delims_z
		);
		decltype(auto) mesh_generator = std::make_shared<SimpleCartesian3DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();

		decltype(auto) time_buffer = time_buffer_generator(gen_t_min, gen_t_max, delims_t);
		decltype(auto) time_generator = std::make_shared<TimeMeshGenerator>(*time_buffer);
		decltype(auto) time_mesh = time_generator->generate();

		// Add couple of mesh points to test points.
		if (points.size() == random_test_points_amount) {
			std::random_device rd;
			std::mt19937 gen_int(rd());
			std::uniform_int_distribution<int> dist_ind(0, mesh->points().size() - 1);
			decltype(auto) p1 = std::dynamic_pointer_cast<PointXYZ>(mesh->point(dist_ind(rd))); points.push_back(p1);
			decltype(auto) p2 = std::dynamic_pointer_cast<PointXYZ>(mesh->point(dist_ind(rd))); points.push_back(p2);
			std::uniform_real_distribution<double> dist_t(gen_t_min, gen_t_max);
			points_times.push_back(dist_t(gen_int));
			points_times.push_back(dist_t(gen_int));
		}

		decltype(auto) num_fem_solver = VectorFEM::create(
			mesh
			, right_side
			, BI
			, nullptr_t()
			, nullptr_t()
			, time_scheme
			, initial_condition
			, time_mesh);

		num_fem_solver.set_solver(slvr);
		num_fem_solver.solve();
		decltype(auto) sln = num_fem_solver.get_solution();


		for (size_t gg(0); gg < 120; ++gg) output_stream << "-"; output_stream << std::endl;
		print_latex_template_line<std::string>(output_stream, "R", "Z", "t", "U", "Uh", "|U - Uh|", "|U - Uh|/U");
		for (size_t pnt_indx(0); pnt_indx < points.size(); ++pnt_indx) {
			// Find necessary solution indexes.
			decltype(auto) ans = test_u->operator()(points[pnt_indx]->x, points[pnt_indx]->y, points[pnt_indx]->z, points_times[pnt_indx]);
			std::array<size_t, 3> sln_indexes = time_mesh->get_indexes(points_times[pnt_indx]);
			decltype(auto) edges_indexes = mesh->get_edges_indexes(points[pnt_indx]);


			std::vector<Edge> selected_edges{ };
			for (const auto& indx : edges_indexes) selected_edges.push_back(mesh->edge(indx));
			std::vector<std::shared_ptr<IPoint>> selected_points
			{
				 mesh->point(selected_edges[0].p1_index),  mesh->point(selected_edges[0].p2_index),
				 mesh->point(selected_edges[3].p1_index),  mesh->point(selected_edges[3].p2_index),
				 mesh->point(selected_edges[8].p1_index),  mesh->point(selected_edges[8].p2_index),
				 mesh->point(selected_edges[11].p1_index), mesh->point(selected_edges[11].p2_index),
			};


			double ti = points_times[pnt_indx];

			// Calculate u^j
			std::vector<double> q{};
			for (const auto& indx : edges_indexes) q.push_back(sln[sln_indexes[2]](indx));
			q = { q[0], q[3], q[8], q[11],
				  q[1], q[2], q[9], q[10],
				  q[4], q[5], q[6], q[7] };
			double t_j = time_mesh->times()[sln_indexes[2]];
			decltype(auto) ans_numeric_j = BasisFunctions::q12(q, selected_points, points[pnt_indx]->x, points[pnt_indx]->y, points[pnt_indx]->z);

			// Calculate u^{j - 1}
			q = {};
			sln_indexes = time_mesh->get_indexes(points_times[pnt_indx]);
			for (const auto& indx : edges_indexes) q.push_back(sln[sln_indexes[1]](indx));
			q = { q[0], q[3], q[8], q[11],
				  q[1], q[2], q[9], q[10],
				  q[4], q[5], q[6], q[7] };
			double t_j_1 = time_mesh->times()[sln_indexes[1]];
			decltype(auto) ans_numeric_j_1 = BasisFunctions::q12(q, selected_points, points[pnt_indx]->x, points[pnt_indx]->y, points[pnt_indx]->z);

			// Calculate u^{j - 2}
			q = {};
			sln_indexes = time_mesh->get_indexes(points_times[pnt_indx]);
			for (const auto& indx : edges_indexes) q.push_back(sln[sln_indexes[0]](indx));
			q = { q[0], q[3], q[8], q[11],
				  q[1], q[2], q[9], q[10],
				  q[4], q[5], q[6], q[7] };
			double t_j_2 = time_mesh->times()[sln_indexes[0]];
			decltype(auto) ans_numeric_j_2 = BasisFunctions::q12(q, selected_points, points[pnt_indx]->x, points[pnt_indx]->y, points[pnt_indx]->z);

			double eta2 = ((ti - t_j_1) * (ti - t_j)) / ((t_j_1 - t_j_2) * (t_j - t_j_2));
			double eta1 = -((ti - t_j_2) * (ti - t_j)) / ((t_j_1 - t_j_2) * (t_j - t_j_1));
			double eta0 = ((ti - t_j_2) * (ti - t_j_1)) / ((t_j - t_j_2) * (t_j - t_j_1));



			std::array<double, 3> num_sln
			{
				eta2 * ans_numeric_j_2[0] + eta1 * ans_numeric_j_1[0] + eta0 * ans_numeric_j[0],
				eta2 * ans_numeric_j_2[1] + eta1 * ans_numeric_j_1[1] + eta0 * ans_numeric_j[1],
				eta2 * ans_numeric_j_2[2] + eta1 * ans_numeric_j_1[2] + eta0 * ans_numeric_j[2],
			};

			std::array<double, 3> abs_diff_curr
			{
				abs(ans[0] - num_sln[0]),
				abs(ans[1] - num_sln[1]),
				abs(ans[2] - num_sln[2]),
			};
			
			std::array<double, 3> rel_diff_curr
			{
				abs((ans[0] - num_sln[0]) / ans[0]),
				abs((ans[1] - num_sln[1]) / ans[1]),
				abs((ans[2] - num_sln[2]) / ans[2]),
			};

			print_latex_template_line<double>(output_stream
											  , points[pnt_indx]->x, points[pnt_indx]->y, points[pnt_indx]->z
											  , points_times[pnt_indx]
											  , ans[0], ans[1], ans[2]
											  , num_sln[0], num_sln[1], num_sln[2]
											  , abs_diff_curr[0], abs_diff_curr[1], abs_diff_curr[2]
											  , rel_diff_curr[0], rel_diff_curr[1], rel_diff_curr[2]);

			abs_diffs[test_iter][pnt_indx] = abs_diff_curr;

		}
		output_stream << std::endl << std::endl;
		delims_t *= 2;
	}

	// Convergence test
	output_stream << "Convergence tests." << std::endl;
	for (size_t i(0); i < points.size(); ++i) {
		output_stream << std::setprecision(8) << std::scientific <<
			"X: " << points[i]->x << " Y: " << points[i]->y << " Z: " << points[i]->z << " t: " << 0.0 << std::endl;
		for (size_t gg(0); gg < 60; ++gg) output_stream << "-"; output_stream << std::endl;
		print_latex_template_line1<std::string, std::string>(output_stream, "k", "|U - Uh|", "D1 / D2", "Log(D1 / D2)");
		for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
			if (test_iter == 0)
				print_latex_template_line1<size_t, double>(output_stream, 1,
					abs_diffs[test_iter][i][0], abs_diffs[test_iter][i][1], abs_diffs[test_iter][i][2],
					0.0, 0.0, 0.0,
					INFINITE, INFINITE, INFINITE);
			else {
				double kek0(0.0);
				double kek1(0.0);
				double kek2(0.0);
				try {
					kek0 = abs_diffs[test_iter - 1][i][0] / abs_diffs[test_iter][i][0];
					kek1 = abs_diffs[test_iter - 1][i][1] / abs_diffs[test_iter][i][1];
					kek2 = abs_diffs[test_iter - 1][i][2] / abs_diffs[test_iter][i][2];
				}
				catch (const std::exception&) {
					kek0 = INFINITE;
					kek1 = INFINITE;
					kek2 = INFINITE;
				}
				print_latex_template_line1<size_t, double>(output_stream, pow(2, test_iter),
					abs_diffs[test_iter][i][0], abs_diffs[test_iter][i][1], abs_diffs[test_iter][i][2],
					kek0, kek1, kek2,
					log2(kek0), log2(kek1), log2(kek2));
			}
		}
		output_stream << std::endl << std::endl << std::endl;
	}
}




void
Tests::v_e_test_constant(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_constant failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_linear_x(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u     = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, x, 1.0 + x }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, x, 1.0 + x }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, x, 1.0 + x }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_linear_x failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_linear_y(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, 0.0, 1.0 + y }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, 0.0, 1.0 + y }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, 0.0, 1.0 + y }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_linear_y failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_linear_z(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u     = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 1.0 + z, z, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 1.0 + z, z, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 1.0 + z, z, 0.0 }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_linear_z failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_linear_xy(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, x, x + y }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, x, x + y }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, x, x + y }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_linear_xy failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_linear_xz(const std::string& file_name){
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ z, x + z, x }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ z, x + z, x }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ z, x + z, x }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_linear_xz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_linear_yz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + z, z, y }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + z, z, y }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + z, z, y }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_linear_yz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_linear_xyz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u     = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + z, x + z, x + y }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + z, x + z, x + y }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + z, x + z, x + y }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_linear_xyz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_quadric_x(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, x * x, x * x }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, x * x - 2.0, x * x - 2.0}; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, x * x, x * x }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_quadric_x failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_quadric_y(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y, 0.0, y*y }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y - 2.0, 0.0, y*y - 2.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y * y, 0.0, y * y }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_quadric_y failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_quadric_z(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ z * z, z*z, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ z * z - 2.0, z * z - 2.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ z * z, z * z, 0.0 }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_quadric_z failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_quadric_xy(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y, x*x, y*y + x*x }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y - 2.0, x*x - 2.0, y*y+x*x - 4.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y * y, x * x, y * y + x * x }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_quadric_xy failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_quadric_xz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ z*z, x*x + z*z, z*z }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ z*z - 2.0, x*x + z*z - 4.0, z*z - 2.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ z * z, x * x + z * z, z * z }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_quadric_xz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_quadric_yz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y + z*z, z*z, y*y }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y + z*z - 4.0, z*z - 2.0, y*y - 2.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y + z*z, z*z, y*y }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_quadric_yz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_quadric_xyz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y + z*z, x*x + z*z, x*x + y*y }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y + z*z - 4.0, x*x + z*z - 4.0, x*x + y*y - 4.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y * y + z * z, x * x + z * z, x * x + y * y }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_quadric_xyz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_exponential_x(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, exp(x), exp(x + 1.0)}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, exp(x), exp(x + 1.0) }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_exponential_x failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_exponential_y(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), 0.0, exp(y + 1.0) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), 0.0, exp(y + 1.0) }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_exponential_y failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_exponential_z(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(z), exp(z + 1.0), 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(z), exp(z + 1.0), 0.0 }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_exponential_z failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_exponential_xy(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), 0.0, exp(z)}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), 0.0, exp(z) }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_exponential_xy failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_exponential_xz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, exp(z), exp(x)}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, exp(z), exp(x) }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_exponential_xz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_exponential_yz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), exp(z), 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), exp(z), 0.0 }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_exponential_yz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_exponential_xyz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), exp(z), exp(x)}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), exp(z), exp(x) }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_exponential_xyz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_trigonometric_x(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, sin(x) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 2.0 * sin(x)}; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, sin(x) }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_trigonometric_x failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_trigonometric_y(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), 0.0, 0.0}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 2.0 * sin(y), 0.0, 0.0}; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), 0.0, 0.0 }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_trigonometric_y failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_trigonometric_z(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, sin(z), 0.0}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 2.0 * sin(z), 0.0}; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, sin(z), 0.0}; })};

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_trigonometric_z failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_trigonometric_xy(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), 0.0, sin(x)}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 2.0*sin(y), 0.0, 2.0*sin(x) }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), 0.0, sin(x) }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_trigonometric_xy failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_trigonometric_xz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, sin(z), sin(x)}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 2.0*sin(z), 2.0*sin(x) }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, sin(z), sin(x) }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_trigonometric_xz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_trigonometric_yz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), sin(z), 0.0}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 2.0*sin(y), 2.0*sin(z), 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), sin(z), 0.0 }; }) };

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_trigonometric_yz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_e_test_trigonometric_xyz(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0; size_t delims_x = 2;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0; size_t delims_y = 2;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 2;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), sin(z), sin(x)}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 2.0 * sin(y), 2.0 * sin(z), 2.0*sin(x)}; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), sin(z), sin(x)}; })};

		// (4) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;			// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_e_test_trigonometric_xyz failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}


void 
Tests::v_p_test_constant(const std::string& file_name) {
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u     = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D {3.0, 2.0, 1.0}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 3.0, 2.0, 1.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{3.0, 2.0, 1.0}; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
							, tests_iterations_amount
							, gen_x_min, gen_x_max, delims_x
							, gen_y_min, gen_y_max, delims_y
							, gen_z_min, gen_z_max, delims_z
							, random_test_points_amount
							, test_u, right_side
							, std::make_shared<std::vector<function3D>>(bI)
							, gen_t_min, gen_t_max, delims_t
							, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_constant failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_linear_t(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t, t, t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t + 1, t + 1, t + 1 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { t, t, t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t, t, t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_constant failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_linear_xt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x+t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + t + 1.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, 0.0, x + t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_linear_xt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_linear_yt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, 0.0, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t + 1.0, 0.0, 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t, 0.0, 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, 0.0, 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_linear_yt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_linear_zt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0,  z + t + 1.0, 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D {  0.0, z + t, 0.0  }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t, 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_linear_zt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_linear_xyt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, 0.0, x + t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t + 1.0, 0.0, x + t + 1.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D {  y + t, 0.0, x + t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, 0.0, x + t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_linear_xyt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_linear_xzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t, x + t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t + 1.0, x + t + 1.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, z + t, x + t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t, x + t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_linear_xzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_linear_yzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, z + t, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t + 1.0, z + t + 1.0, 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t, z + t, 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, z + t, 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_linear_yzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_linear_xyzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, z + t, x + t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t + 1.0, z + t + 1.0, x + t + 1.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t, z + t, x + t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, z + t, x + t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_linear_xyzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_quadric_t(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t * t, t * t, t * t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t * t + 2.0 * t, t * t + 2.0 * t, t * t + 2.0 * t }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { t * t, t * t, t * t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t * t, t * t, t * t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_quadric_t failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_quadric_xt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + t * t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + t * t + 2.0 * t }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, 0.0, x + t * t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + t * t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_quadric_xt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_quadric_yt(const std::string& file_name) {
		try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, 0.0, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t + 2.0*t, 0.0, 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t * t, 0.0, 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, 0.0, 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_quadric_yt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_quadric_zt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t * t, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t * t + 2.0 * t, 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, z + t * t, 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t * t, 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_quadric_zt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_quadric_xyt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, 0.0, x + t * t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t + 2.0 * t, 0.0, x + t * t + 2.0 * t }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t * t, 0.0, x + t * t  }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, 0.0, x + t * t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_quadric_xyt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_quadric_xzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t * t, x + t * t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t * t + 2.0 * t, x + t * t + 2.0 * t }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, z + t * t, x + t * t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + t * t, x + t * t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_quadric_xyt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_quadric_yzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, z + t * t, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t + 2.0 * t, z + t * t + 2.0 * t, 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t * t, z + t * t, 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, z + t * t, 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_quadric_yzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_quadric_xyzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, z + t * t, x + t * t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t + 2.0 * t, z + t * t + 2.0 * t, x + t * t + 2.0 * t }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t * t, z + t * t, x + t * t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, z + t * t, x + t * t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_quadric_xyzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_exponential_t(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(t), exp(t), exp(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 2.0 * exp(t), 2.0 * exp(t), 2.0 * exp(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { exp(t), exp(t), exp(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(t), exp(t), exp(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_exponential_t failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_exponential_xt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + exp(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + 2.0 * exp(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, 0.0, x + exp(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + exp(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_exponential_xt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_exponential_yt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), 0.0, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + 2.0 * exp(t), 0.0, 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + exp(t), 0.0, 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), 0.0, 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_exponential_yt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_exponential_zt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + exp(t), 0.0}; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + 2.0 * exp(t), 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, z + exp(t), 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + exp(t), 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_exponential_zt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_exponential_xyt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), 0.0, x + exp(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + 2.0 * exp(t), 0.0, x + 2.0 * exp(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + exp(t), 0.0, x + exp(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), 0.0, x + exp(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_exponential_xyt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_exponential_xzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + exp(t), x + exp(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + 2.0 * exp(t), x + 2.0 * exp(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, z + exp(t), x + exp(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + exp(t), x + exp(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_exponential_xzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_exponential_yzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), z + exp(t), 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + 2.0 * exp(t), z + 2.0 * exp(t), 0.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + exp(t), z + exp(t), 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), z + exp(t), 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_exponential_yzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_exponential_xyzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), z + exp(t), x + exp(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + 2.0 * exp(t), z + 2.0 * exp(t), x + 2.0 * exp(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + exp(t), z + exp(t), x + exp(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), z + exp(t), x + exp(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_exponential_yzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_trigonometric_t(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(t), cos(t), sin(t) + cos(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ cos(t), -sin(t), cos(t) - sin(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { sin(t), cos(t), sin(t) + cos(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(t), cos(t), sin(t) + cos(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_trigonometric_t failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_trigonometric_xt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + sin(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + sin(t) + cos(t)}; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, 0.0, x + sin(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, x + sin(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_trigonometric_xt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_trigonometric_yt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), 0.0, 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t) + cos(t), 0.0, 0.0}; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + sin(t), 0.0, 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), 0.0, 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_trigonometric_yt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_trigonometric_zt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + sin(t), 0.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + sin(t) + cos(t), 0.0}; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, z + sin(t), 0.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + sin(t), 0.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_trigonometric_zt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_trigonometric_xyt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), 0.0, x + sin(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t) + cos(t), 0.0, x + sin(t) + cos(t)}; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + sin(t), 0.0, x + sin(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), 0.0, x + sin(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_trigonometric_xyt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_trigonometric_xzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + sin(t), x + sin(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + sin(t) + cos(t), x + sin(t) + cos(t)}; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 0.0, z + sin(t), x + sin(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, z + sin(t), x + sin(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_trigonometric_xzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_trigonometric_yzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0; const double gen_x_max = 4.0; size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0; size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), 0.0, x + sin(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t) + cos(t), 0.0, x + sin(t) + cos(t)}; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + sin(t), 0.0, x + sin(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), 0.0, x + sin(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_trigonometric_yzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::v_p_test_trigonometric_xyzt(const std::string& file_name) {
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 5;

		// (1) Set mesh parameters.
		const double gen_x_min = 0.0;	const double gen_x_max = 4.0;	size_t delims_x = 8;
		const double gen_y_min = 0.0;	const double gen_y_max = 4.0;	size_t delims_y = 8;
		const double gen_z_min = 0.0;	const double gen_z_max = 4.0;	size_t delims_z = 8;

		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Set random points amount.
		size_t random_test_points_amount = 5;

		// (3) Set equation parameters
		auto test_u		= std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), z + sin(t), x + sin(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t) + cos(t), z + sin(t) + cos(t), x + sin(t) + cos(t)}; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + sin(t), z + sin(t), x + sin(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), z + sin(t), x + sin(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, gen_x_min, gen_x_max, delims_x
			, gen_y_min, gen_y_max, delims_y
			, gen_z_min, gen_z_max, delims_z
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_trigonometric_xyzt failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

#pragma endregion


#pragma region VectorHexahedronTests

void 
Tests::generate_random_points(std::vector<std::shared_ptr<PointXYZ>>& test_points
							, const size_t& test_points_amount
							, const std::vector<std::shared_ptr<PointXYZ>>& points) {
	throw std::exception("Not implemented");
}

void 
Tests::generate_random_points(std::vector<std::shared_ptr<PointXYZ>>& test_points
							, std::vector<double>& times
							, const size_t& test_points_amount
							, const std::vector<std::shared_ptr<PointXYZ>>& points
							, const double& t_min, const double& t_max) {
	throw std::exception("Not implemented");
}

auto
Tests::vector_test_buffer_generator(const std::vector<std::array<double, 3>>& points, 
									const size_t& delims_x, const size_t& delims_y, const size_t& delims_z) -> std::shared_ptr<CurvedCartesian3DBuffer> {
	decltype(auto) buff = std::make_shared<CurvedCartesian3DBuffer>(
		surfaces_x, surfaces_y, surfaces_z,
		points,
		fields_amount,
		fields,
		std::vector<std::pair<size_t, double>> {{delims_x, 1.0}, {delims_x, 1.0}},
		std::vector<std::pair<size_t, double>> {{delims_y, 1.0}, {delims_y, 1.0}},
		std::vector<std::pair<size_t, double>> {{delims_z, 1.0}, {delims_z, 1.0}},
		borders_amount,
		borders);
	return buff;
}


void 
Tests::elliptic_test_engine(std::ostream& output_stream, const size_t& tests_iterations_amount
						  , const std::vector<std::array<double, 3>>& points
						  , const size_t& random_test_points_amount
						  , std::shared_ptr<function3D> test_u, std::shared_ptr<function3D> right_side
						  , std::shared_ptr<std::vector<function3D>> BI) {

	size_t delims_x(1), delims_y(1), delims_z(1);

	// Initialize matrix of absolute differences.
	std::vector<std::vector<std::array<double, 3>>> abs_diffs(tests_iterations_amount);
	for (size_t i(0); i < tests_iterations_amount; ++i) abs_diffs[i].resize(random_test_points_amount + 2);

	std::vector<std::shared_ptr<PointXYZ>> test_points = {
		std::make_shared<PointXYZ>(0.3125, 0.3125, 0.3625),
		std::make_shared<PointXYZ>(0.625, 0.375, 0.525),
		std::make_shared<PointXYZ>(0.3125, 0.6875, 0.8625),
		std::make_shared<PointXYZ>(0.6875, 0.3125, 0.8625)
	};
	//generate_random_points(test_points, random_test_points_amount,
	//	gen_x_min, gen_x_max,
	//	gen_y_min, gen_y_max,
	//	gen_z_min, gen_z_max);

	// Set Solver.
	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters x: " << delims_x << ". Delimeters y: " << delims_y << ". Delimeters z: " << delims_z << std::endl;

		// Mesh generation.
		decltype(auto) mesh_buffer = vector_test_buffer_generator(points
			, delims_x, delims_y, delims_z);
		decltype(auto) mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();


		// Add couple of mesh points to test points.
		/*
		if (points.size() == random_test_points_amount) {
			std::random_device rd;
			std::mt19937 gen_int(rd());
			std::uniform_int_distribution<int> dist_ind(0, mesh->points().size() - 1);
			decltype(auto) p1 = std::dynamic_pointer_cast<PointXYZ>(mesh->point(dist_ind(rd))); points.push_back(p1);
			decltype(auto) p2 = std::dynamic_pointer_cast<PointXYZ>(mesh->point(dist_ind(rd))); points.push_back(p2);
		}
		*/

		// Set numerical solver.
		decltype(auto) num_fem_solver = VectorFEM::create(mesh
			, right_side, BI
			, nullptr_t(), nullptr_t());

		num_fem_solver.set_solver(slvr);
		num_fem_solver.solve();
		decltype(auto) sln = num_fem_solver.get_solution();

		for (size_t i(0); i < sln.size(); ++i) {
			output_stream << "Solution index: " << i << std::endl;
			for (size_t gg(0); gg < 120; ++gg) output_stream << "-"; output_stream << std::endl;
			print_latex_template_line<std::string>(output_stream, "R", "Z", "t", "U", "Uh", "|U - Uh|", "|U - Uh|/U");
			for (size_t j(0); j < test_points.size(); ++j) {
				decltype(auto) ans = test_u->operator()(test_points[j]->x, test_points[j]->y, test_points[j]->z, 0.0);
				decltype(auto) ans_numeric = get_solution_at_point(mesh
					, std::make_shared<VectorFEM>(num_fem_solver)
					, std::make_shared<PointXYZ>(test_points[j]->x, test_points[j]->y, test_points[j]->z)
					, 0.0);
				decltype(auto) conv_ans = std::dynamic_pointer_cast<PointXYZ>(ans_numeric);


				/*
				decltype(auto) edges_indexes = mesh->get_edges_indexes(test_points[j]);

				std::vector<double> q{};
				std::vector<Edge> selected_edges{ };
				for (const auto& indx : edges_indexes) q.push_back(sln[i](indx));
				for (const auto& indx : edges_indexes) selected_edges.push_back(mesh->edge(indx));

				q = { q[0], q[3], q[8], q[11],
					  q[1], q[2], q[9], q[10],
					  q[4], q[5], q[6], q[7] };

				std::vector<std::shared_ptr<IPoint>> selected_points
				{
					 mesh->point(selected_edges[0].p1_index),  mesh->point(selected_edges[0].p2_index),
					 mesh->point(selected_edges[3].p1_index),  mesh->point(selected_edges[3].p2_index),
					 mesh->point(selected_edges[8].p1_index),  mesh->point(selected_edges[8].p2_index),
					 mesh->point(selected_edges[11].p1_index), mesh->point(selected_edges[11].p2_index),
				};

				decltype(auto) ans_numeric = BasisFunctions::q12(q, selected_points, points[j]->x, points[j]->y, points[j]->z);
				*/
				decltype(auto) abs_diff_curr = std::vector<double>
				{
					abs(ans[0] - conv_ans->x),
					abs(ans[1] - conv_ans->y),
					abs(ans[2] - conv_ans->z),
				};

				decltype(auto) rel_diff_curr = std::vector<double>
				{
					abs((ans[0] - conv_ans->x) / ans[0]),
					abs((ans[1] - conv_ans->y) / ans[1]),
					abs((ans[2] - conv_ans->z) / ans[2]),
				};

				print_latex_template_line<double>(output_stream,
					test_points[j]->x, test_points[j]->y, test_points[j]->z, 0.0,
					ans[0], ans[1], ans[2],
					conv_ans->x, conv_ans->y, conv_ans->z,
					abs_diff_curr[0], abs_diff_curr[1], abs_diff_curr[2],
					rel_diff_curr[0], rel_diff_curr[1], rel_diff_curr[2]);

				abs_diffs[test_iter][j][0] = abs_diff_curr[0];
				abs_diffs[test_iter][j][1] = abs_diff_curr[1];
				abs_diffs[test_iter][j][2] = abs_diff_curr[2];
			}
			output_stream << std::endl << std::endl;
		}
		delims_x *= 2; delims_y *= 2; delims_z *= 2;


	}
}

void
Tests::generate_random_points(std::vector<double>& points_times
							, const size_t& random_test_points_amount
							, const double& t_min, const double& t_max) {
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double> dist_t(t_min, t_max);
	for (size_t i(0); i < random_test_points_amount; ++i) points_times.push_back(dist_t(gen));
}

void 
Tests::parabolic_test_engine(std::ostream& output_stream, const size_t& tests_iterations_amount
						   , const std::vector<std::array<double, 3>>& points
						   , const size_t& random_test_points_amount
						   , std::shared_ptr<function3D> test_u
						   , std::shared_ptr<function3D> right_side
						   , std::shared_ptr<std::vector<function3D>> BI
						   , const double& t_min, const double& t_max, size_t& delims_t
						   , std::shared_ptr<function3D> initial_condition) {

	size_t delims_x(4), delims_y(4), delims_z(4);


	std::vector<std::vector<std::array<double, 3>>> abs_diffs(tests_iterations_amount);
	for (size_t i(0); i < tests_iterations_amount; ++i) abs_diffs[i].resize(random_test_points_amount + 2);

	// Generate random points.
	std::vector<std::shared_ptr<PointXYZ>> test_points = {
		std::make_shared<PointXYZ>(0.3125, 0.3125, 0.3625),
		std::make_shared<PointXYZ>(0.625, 0.375, 0.525),
		std::make_shared<PointXYZ>(0.3125, 0.6875, 0.8625),
		std::make_shared<PointXYZ>(0.6875, 0.3125, 0.8625)
	};
	std::vector<double> points_times = {};
	generate_random_points(points_times, tests_iterations_amount, t_min, t_max);

	// Set time parameters.
	decltype(auto) time_scheme = std::make_shared<ImplicitTimeScheme>(ImplicitTimeScheme::create(2));

	// Set SLAE solver.
	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	output_stream << "Approximation tests." << std::endl;
	for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
		output_stream << "Delimeters x: " << delims_x
					  << ". Delimeters y: " << delims_y
					  << ". Delimeters z: " << delims_z
					  << ". Delimeters t:" << delims_t << std::endl;

		decltype(auto) mesh_buffer = vector_test_buffer_generator(points, delims_x, delims_y, delims_z);

		decltype(auto) mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();

		decltype(auto) time_buffer = time_buffer_generator(t_min, t_max, delims_t);
		decltype(auto) time_generator = std::make_shared<TimeMeshGenerator>(*time_buffer);
		decltype(auto) time_mesh = time_generator->generate();



		decltype(auto) num_fem_solver = VectorFEM::create(
			mesh
			, right_side
			, BI
			, nullptr_t()
			, nullptr_t()
			, time_scheme
			, initial_condition
			, time_mesh);

		num_fem_solver.set_solver(slvr);
		num_fem_solver.solve();
		decltype(auto) sln = num_fem_solver.get_solution();


		for (size_t gg(0); gg < 120; ++gg) output_stream << "-"; output_stream << std::endl;
		print_latex_template_line<std::string>(output_stream, "R", "Z", "t", "U", "Uh", "|U - Uh|", "|U - Uh|/U");
		for (size_t pnt_indx(0); pnt_indx < test_points.size(); ++pnt_indx) {
			// Find necessary solution indexes.
			decltype(auto) ans = test_u->operator()(test_points[pnt_indx]->x, test_points[pnt_indx]->y, test_points[pnt_indx]->z, points_times[pnt_indx]);
			std::array<size_t, 3> sln_indexes = time_mesh->get_indexes(points_times[pnt_indx]);
			
			decltype(auto) ans_numeric = get_solution_at_point1(mesh
									   , time_mesh
									   , std::make_shared<VectorFEM>(num_fem_solver)
									   , std::make_shared<PointXYZ>(test_points[pnt_indx]->x, test_points[pnt_indx]->y, test_points[pnt_indx]->z)
									   , points_times[pnt_indx]);
			decltype(auto) conv_ans = std::dynamic_pointer_cast<PointXYZ>(ans_numeric);

			
			
			
			

			std::array<double, 3> abs_diff_curr
			{
				abs(ans[0] - conv_ans->x),
				abs(ans[1] - conv_ans->y),
				abs(ans[2] - conv_ans->z),
			};

			std::array<double, 3> rel_diff_curr
			{
				abs((ans[0] - conv_ans->x) / ans[0]),
				abs((ans[1] - conv_ans->y) / ans[1]),
				abs((ans[2] - conv_ans->z) / ans[2]),
			};

			print_latex_template_line<double>(output_stream
				, test_points[pnt_indx]->x, test_points[pnt_indx]->y, test_points[pnt_indx]->z
				, points_times[pnt_indx]
				, ans[0], ans[1], ans[2]
				, conv_ans->x, conv_ans->y, conv_ans->z
				, abs_diff_curr[0], abs_diff_curr[1], abs_diff_curr[2]
				, rel_diff_curr[0], rel_diff_curr[1], rel_diff_curr[2]);

			abs_diffs[test_iter][pnt_indx] = abs_diff_curr;

		}
		output_stream << std::endl << std::endl;
		delims_t *= 2;
	}

	// Convergence test
	output_stream << "Convergence tests." << std::endl;
	for (size_t i(0); i < test_points.size(); ++i) {
		output_stream << std::setprecision(8) << std::scientific <<
			"X: " << test_points[i]->x << " Y: " << test_points[i]->y << " Z: " << test_points[i]->z << " t: " << 0.0 << std::endl;
		for (size_t gg(0); gg < 60; ++gg) output_stream << "-"; output_stream << std::endl;
		print_latex_template_line1<std::string, std::string>(output_stream, "k", "|U - Uh|", "D1 / D2", "Log(D1 / D2)");
		for (size_t test_iter(0); test_iter < tests_iterations_amount; ++test_iter) {
			if (test_iter == 0)
				print_latex_template_line1<size_t, double>(output_stream, 1,
					abs_diffs[test_iter][i][0], abs_diffs[test_iter][i][1], abs_diffs[test_iter][i][2],
					0.0, 0.0, 0.0,
					INFINITE, INFINITE, INFINITE);
			else {
				double kek0(0.0);
				double kek1(0.0);
				double kek2(0.0);
				try {
					kek0 = abs_diffs[test_iter - 1][i][0] / abs_diffs[test_iter][i][0];
					kek1 = abs_diffs[test_iter - 1][i][1] / abs_diffs[test_iter][i][1];
					kek2 = abs_diffs[test_iter - 1][i][2] / abs_diffs[test_iter][i][2];
				}
				catch (const std::exception&) {
					kek0 = INFINITE;
					kek1 = INFINITE;
					kek2 = INFINITE;
				}
				print_latex_template_line1<size_t, double>(output_stream, pow(2, test_iter),
					abs_diffs[test_iter][i][0], abs_diffs[test_iter][i][1], abs_diffs[test_iter][i][2],
					kek0, kek1, kek2,
					log2(kek0), log2(kek1), log2(kek2));
			}
		}
		output_stream << std::endl << std::endl << std::endl;
	}
}


void 
Tests::hex_v_e_test_constant_default_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
						   , default_points
						   , random_test_points_amount
						   , test_u, right_side
						   , std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_constant_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_e_test_linear_default_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, z, x }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, z, x }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, z, x }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_linear_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_e_test_quadric_default_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y, z*z, x*x }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y*y - 2, z*z - 2, x*x-2 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y * y, z * z, x * x }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_quadric_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_e_test_exponential_default_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), exp(z), exp(x) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), exp(z), exp(x) }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_exponential_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_e_test_trigonometric_default_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), sin(z), sin(x) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 2.0*sin(y), 2.0 * sin(z), 2.0 * sin(x) }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), sin(z), sin(x) }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_trigonometric_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}




void 
Tests::hex_v_e_test_constant_isoparametric_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, isoparametric_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_constant_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_e_test_linear_isoparametric_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, z, x }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, z, x }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y, z, x }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, isoparametric_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_linear_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_e_test_quadric_isoparametric_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y * y, z * z, x * x }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y * y - 2, z * z - 2, x * x - 2 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ y * y, z * z, x * x }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, isoparametric_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_quadric_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_e_test_exponential_isoparametric_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), exp(z), exp(x) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 0.0, 0.0, 0.0 }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ exp(y), exp(z), exp(x) }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, isoparametric_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_exponential_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}

}

void 
Tests::hex_v_e_test_trigonometric_isoparametric_mesh(const std::string& file_name) {
	try {
		// (0) Set test parameters.
		const size_t tests_iterations_amount = 4;

		// (1) Immutable !!!
		size_t random_test_points_amount = 4;

		// (2) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), sin(z), sin(x) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 2.0 * sin(y), 2.0 * sin(z), 2.0 * sin(x) }; });
		std::vector<function3D> BI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D{ sin(y), sin(z), sin(x) }; }) };

		// (3) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console


		elliptic_test_engine(output_stream, tests_iterations_amount
			, isoparametric_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(BI));

		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_e_test_trigonometric_default_mesh failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}



void 
Tests::hex_v_p_test_constant_default_mesh(const std::string& file_name) {
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { 3.0, 2.0, 1.0 }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ 3.0, 2.0, 1.0 }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		//std::ostream& output_stream = fout;				// File
		std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::v_p_test_constant failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_p_test_linear_default_mesh0(const std::string& file_name) {
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, z + t, x + t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t + 1.0, z + t + 1.0, x + t + 1.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t, z + t, x + t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t, z + t, x + t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_p_test_linear_default_mesh0 failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_p_test_linear_default_mesh1(const std::string& file_name) {
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t, t, t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t + 1.0, t + 1.0, t + 1.0 }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { t, t, t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t, t, t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_p_test_linear_default_mesh0 failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_p_test_quadric_default_mesh0(const std::string& file_name){
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, z + t * t, x + t * t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t + 2*t, z + t * t + 2*t, x + t * t + 2*t }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + t * t, z + t * t, x + t * t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + t * t, z + t * t, x + t * t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_p_test_linear_default_mesh0 failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void 
Tests::hex_v_p_test_quadric_default_mesh1(const std::string& file_name){ 
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t * t, t * t, t * t }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t * t + 2 * t, t * t + 2 * t, t * t + 2 * t }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { t * t, t * t, t * t }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ t * t, t * t, t * t }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_p_test_linear_default_mesh0 failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}

}

void 
Tests::hex_v_p_test_exponential_default_mesh0(const std::string& file_name){ 
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), z + exp(t), x + exp(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + 2*exp(t), z + 2*exp(t), x + 2*exp(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + exp(t), z + exp(t), x + exp(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), z + exp(t), x + exp(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_p_test_linear_default_mesh0 failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void Tests::hex_v_p_test_exponential_default_mesh1(const std::string& file_name){ 
}

void 
Tests::hex_v_p_test_trigonometric_default_mesh0(const std::string& file_name){ 
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), z + sin(t), x + sin(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t) + cos(t), z + sin(t) + cos(t), x + sin(t) + cos(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + sin(t), z + sin(t), x + sin(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), z + sin(t), x + sin(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, default_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_p_test_linear_default_mesh0 failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void Tests::hex_v_p_test_trigonometric_default_mesh1(const std::string& file_name){ 
}


// Isoparametric mesh.

void Tests::hex_v_p_test_constant_isoparametric_mesh(const std::string& file_name){ 
}

void Tests::hex_v_p_test_linear_isoparametric_mesh0(const std::string& file_name){ 
}

void Tests::hex_v_p_test_linear_isoparametric_mesh1(const std::string& file_name){ 
}

void Tests::hex_v_p_test_quadric_isoparametric_mesh0(const std::string& file_name){ 
}

void Tests::hex_v_p_test_quadric_isoparametric_mesh1(const std::string& file_name){ 
}

void 
Tests::hex_v_p_test_exponential_isoparametric_mesh0(const std::string& file_name){ 
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), z + exp(t), x + exp(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + 2 * exp(t), z + 2 * exp(t), x + 2 * exp(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + exp(t), z + exp(t), x + exp(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + exp(t), z + exp(t), x + exp(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, isoparametric_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_p_test_linear_default_mesh0 failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void Tests::hex_v_p_test_exponential_isoparametric_mesh1(const std::string& file_name){ 
}

void 
Tests::hex_v_p_test_trigonometric_isoparametric_mesh0(const std::string& file_name){ 
	decltype(auto) flgr = std::make_unique<FileLogger>();
	try {
		// (0) Set tests amount.
		const size_t tests_iterations_amount = 4;

		// (1) Set time mesh parameters.
		const double gen_t_min = 0.0;	const double gen_t_max = 10.0; size_t delims_t = 4;

		// (2) Immutable.
		size_t random_test_points_amount = 4;

		// (3) Set equation parameters
		auto test_u = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), z + sin(t), x + sin(t) }; });
		auto right_side = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t) + cos(t), z + sin(t) + cos(t), x + sin(t) + cos(t) }; });
		std::vector<function3D> bI = { ([](double x, double y, double z, double t) -> vector3D { return vector3D { y + sin(t), z + sin(t), x + sin(t) }; }) };

		// (4) Set time parameters
		auto initial_condition = std::make_shared<function3D>([](double x, double y, double z, double t) -> vector3D { return vector3D{ y + sin(t), z + sin(t), x + sin(t) }; });

		// (5) Set output stream.
		decltype(auto) writing_path = _test_output_path + file_name;
		std::ofstream fout(writing_path);
		std::ostream& output_stream = fout;				// File
		//std::ostream& output_stream = std::cout;		// Console

		parabolic_test_engine(output_stream
			, tests_iterations_amount
			, isoparametric_points
			, random_test_points_amount
			, test_u, right_side
			, std::make_shared<std::vector<function3D>>(bI)
			, gen_t_min, gen_t_max, delims_t
			, initial_condition);
		fout.close();
	}
	catch (const std::exception& ex) {
		std::cout << "Test Tests::hex_v_p_test_linear_default_mesh0 failed: " << std::endl;
		std::cout << ex.what() << std::endl;
	}
}

void Tests::hex_v_p_test_trigonometric_isoparametric_mesh1(const std::string& file_name){ 
}

#pragma endregion