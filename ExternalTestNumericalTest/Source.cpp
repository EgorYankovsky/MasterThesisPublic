#include <TasksHeader.h>
#include <FiniteMethods.h>
#include <Solvers.h>
#include <MeshHeader.h>
#include <LoggersHeader.h>
#include <MathematicalObjects.h>
#include <iomanip>
#include <random>
#include <limits>

#include "TestsHeader.h"

static void 
test_vector() {
	// space mesh.

	decltype(auto) mesh_buffer = std::make_shared<SimpleCartesian3DBuffer>(
		std::vector<double_t> {0.0, 4.0},									// x
		//		std::vector<std::pair<size_t, double_t>> { {16, 1.0},},		// x delim
		std::vector<std::pair<size_t, double_t>> { {2, 1.0}, },				// x delim
		std::vector<double_t> {0.0, 4.0},									// y
		//		std::vector<std::pair<size_t, double_t>> { {16, 1.0},},		// y delim
		std::vector<std::pair<size_t, double_t>> { {2, 1.0}, },				// y delim
		std::vector<double_t> {0.0, 4.0},									// z
		//		std::vector<std::pair<size_t, double_t>> { {16, 1.0}},		// z delim
		std::vector<std::pair<size_t, double_t>> { {2, 1.0}},				// z delim
		1,																	// unique areas amount
		std::vector<field3D>{												// areas descript
			{{0, 1, 0, 1, 0, 1}, { 1.0, 1.0, 1.0 }}},
		6,																	// unique borders amount
		std::vector<std::array<size_t, 8>>{
		std::array<size_t, 8>{ 1, 1, 0, 1, 0, 1, 0, 0 },					// borders descript
		std::array<size_t, 8>{ 1, 1, 0, 1, 0, 1, 1, 1 },
		std::array<size_t, 8>{ 1, 1, 0, 1, 0, 0, 0, 1 },
		std::array<size_t, 8>{ 1, 1, 0, 1, 1, 1, 0, 1 },
		std::array<size_t, 8>{ 1, 1, 0, 0, 0, 1, 0, 1 },
		std::array<size_t, 8>{ 1, 1, 1, 1, 0, 1, 0, 1 }, }
	);
	decltype(auto) mesh_generator = std::make_shared<SimpleCartesian3DMeshGenerator>(*mesh_buffer);
	decltype(auto) mesh = mesh_generator->generate();

	auto right_side = std::make_shared<function3D>([](double_t x, double_t y, double_t z, double_t t) -> vector3D { return vector3D{ 2.0, 2.0, 2.0 }; });
	std::vector<function3D> bI = { ([](double_t x, double_t y, double_t z, double_t t) -> vector3D {return vector3D{ 2.0, 2.0, 2.0 }; }) };

	// Time parameters
	auto initial_condition = [](double_t x, double_t y, double_t z, double_t t) -> vector3D { return vector3D{ 2.0, 2.0, 2.0 }; };
	std::vector<double_t> times = { 0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0 };
	decltype(auto) ptimes = std::make_shared<std::vector<double_t>>(times);
	decltype(auto) time_scheme = std::make_shared<ImplicitTimeScheme>(ImplicitTimeScheme::create(2));

	decltype(auto) slvr = std::make_shared<PardisoSolver>();


	decltype(auto) num_fem_solver = VectorFEM::create(
		mesh
		, right_side
		, std::make_shared<std::vector<function3D>>(bI)
		, nullptr_t()
		, nullptr_t());

	num_fem_solver.set_solver(slvr);
	num_fem_solver.solve();
	decltype(auto) sln = num_fem_solver.get_solution();
	
	
	size_t time_index(0);
	if (sln.size() != times.size()) std::cout << "Full shit, maan" << std::endl;
	for (const auto& v : sln) {
		std::cout << "Time: " << times[time_index] << std::endl;
		for (size_t i(0); i < v.get_size(); ++i)
			std::cout << std::scientific << std::setprecision(15) << v(i) << std::endl;
		time_index++;
		std::cout << std::endl;
	}
}

//const std::string _test_output_path = "..\\Data\\Output\\TestTable.txt";

static void test_constant() {

	double_t gen_r_min = 1.0;
	double_t gen_r_max = 5.0;
	size_t delims_r = 4;

	double_t gen_z_min = 0.0;
	double_t gen_z_max = 4.0;
	size_t delims_z = 4;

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

	// Generate random test points.
	size_t random_test_points_amount = 5;
	std::vector<std::shared_ptr<PointRZ>> points = {};
	decltype(auto) r_min = mesh_buffer->points_r().front();
	decltype(auto) r_max = mesh_buffer->points_r().back();

	decltype(auto) z_min = mesh_buffer->points_z().front();
	decltype(auto) z_max = mesh_buffer->points_z().back();

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<double_t> dist_r(r_min, r_max);
	std::uniform_real_distribution<double_t> dist_z(z_min, z_max);
	for (size_t i(0); i < random_test_points_amount; ++i)
		points.push_back(std::make_shared<PointRZ>(dist_r(gen), dist_z(gen)));

	// Equation parameters.

	auto test_u = [](double_t r, double_t z, double_t t) -> double_t { return 4.0; };

	auto right_side = std::make_shared<function2D>([](double_t r, double_t z, double_t t) -> double_t { return 4.0 / (r * r); });
	std::vector<function2D> bI = { ([](double_t r, double_t z, double_t t) -> double_t { return 4.0; }) };
	decltype(auto) slvr = std::make_shared<PardisoSolver>();


	std::ofstream fout("..\\Data\\Output\\TestTests.txt");
	for (size_t test_iter(0); test_iter < 5; ++test_iter) {
		for (size_t hhh(0); hhh < 64; ++hhh) fout << "--"; fout << std::endl;
		decltype(auto) mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(*mesh_buffer);
		decltype(auto) mesh = mesh_generator->generate();

		if (points.size() == random_test_points_amount) {
			std::mt19937 gen_int(rd());
			std::uniform_int_distribution<int> dist_ind(0, mesh->points().size());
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

		fout << "TestFEM::EllipticTestConstant" << std::endl << std::endl << std::endl;
		for (size_t i(0); i < sln.size(); ++i) {
			fout << "Solution index: " << i << std::endl;
			for (size_t j(0); j < points.size(); ++j) {
				decltype(auto) ans = test_u(points[j]->r, points[j]->z, 0.0);
				fout << std::scientific << std::setprecision(8) << "U(" << points[j]->r << ", " << points[j]->z << ", t" << ") = " << ans << std::endl;
				decltype(auto) points_indexes = mesh->get_points_indexes(points[j]);
				std::vector<double_t> q{};
				std::vector<std::shared_ptr<IPoint>> selected_points{};
				for (const auto& indx : points_indexes) q.push_back(sln[i](indx));
				for (const auto& indx : points_indexes) selected_points.push_back(mesh->point(indx));
				decltype(auto) ans_numeric = BasisFunctions::q4(q, selected_points, points[j]->r, points[j]->z);
				fout << std::scientific << std::setprecision(8) << "Uh(" << points[j]->r << ", " << points[j]->z << ", t" << ") = " << ans_numeric << std::endl;
				fout << std::scientific << std::setprecision(8) << abs(ans - ans_numeric) << std::endl;
			}
			fout << std::endl << std::endl;
		}

		delims_r *= 2; delims_z *= 2;

		mesh_buffer = std::make_shared<SimpleCylindrical2DBuffer>(
			std::vector<double_t> {gen_r_min, gen_r_max},									// r
			std::vector<std::pair<size_t, double_t>> { {delims_r, 1.0}, },				// r delim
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


	}
}

static void 
test_scalar() {
	// Space mesh
	decltype(auto) mesh_buffer = std::make_shared<SimpleCylindrical2DBuffer>(
		std::vector<double_t> {1.0, 5.0},									// r
//		std::vector<std::pair<size_t, double_t>> { {16, 1.0},},		// r delim
		std::vector<std::pair<size_t, double_t>> { {8, 1.0},},		// r delim
//		std::vector<std::pair<size_t, double_t>> { {2, 1.0},},		// r delim
		std::vector<double_t> {0.0, 4.0},									// z
//		std::vector<std::pair<size_t, double_t>> { {16, 1.0}},		// z delim
		std::vector<std::pair<size_t, double_t>> { {8, 1.0}},		// z delim
//		std::vector<std::pair<size_t, double_t>> { {2, 1.0}},		// z delim
		1,																		// unique areas amount
		std::vector<field2D>{													// areas descript
			{{0, 1, 0, 1}, { 1.0, 1.0, 1.0 }}},
		4,																		// unique borders amount
		std::vector<std::array<size_t, 6>>{
			std::array<size_t, 6>{ 1, 1, 0, 1, 0, 0 },								// borders descript
			std::array<size_t, 6>{ 1, 1, 0, 1, 1, 1 },
			std::array<size_t, 6>{ 1, 1, 0, 0, 0, 1 },
			std::array<size_t, 6>{ 1, 1, 1, 1, 0, 1 }, }
	);
	decltype(auto) mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(*mesh_buffer);
	decltype(auto) mesh = mesh_generator->generate();



	// Equation parameters.
	auto right_side = std::make_shared<function2D>([](double_t r, double_t z, double_t t) -> double_t { return r; });
	std::vector<function2D> bI = { ([](double_t r, double_t z, double_t t) -> double_t { return r * t; }) };
	
	
	
	// Time parameters
	auto initial_condition = [](double_t r, double_t z, double_t t) -> double_t { return r * t; };
	std::vector<double_t> times = { 0.0, 10.0 };
	decltype(auto) time_buffer = std::make_shared<TimeBuffer>(
		  std::vector<double_t> {0.0, 10.0}
		, std::vector<std::pair<size_t, double_t>> {{5, 1.0}}
		, TimeScheme::Implicit
		, 2);
	decltype(auto) time_generator = std::make_shared<TimeMeshGenerator>(*time_buffer);

	decltype(auto) time_mesh = time_generator->generate();
	decltype(auto) ptimes = std::make_shared<std::vector<double_t>>(times);
	decltype(auto) time_scheme = std::make_shared<ImplicitTimeScheme>(ImplicitTimeScheme::create(2));


	decltype(auto) slvr = std::make_shared<PardisoSolver>();

	//decltype(auto) num_fem_solver = FEM::create(
	//	mesh
	//	, right_side
	//	, std::make_shared<std::vector<function2D>>(bI)
	//	, nullptr_t()
	//	, nullptr_t());
	decltype(auto) num_fem_solver = FEM::create(
		mesh
		, right_side
		, std::make_shared<std::vector<function2D>>(bI)
		, nullptr_t()
		, nullptr_t()
		, time_scheme
		, std::make_shared<function2D>(initial_condition)
		, time_mesh);
	num_fem_solver.set_solver(slvr);
	num_fem_solver.solve();
	decltype(auto) sln = num_fem_solver.get_solution();

	size_t time_index(0);
	if (sln.size() != times.size()) std::cout << "Full shit, maan" << std::endl;
	for (const auto& v : sln) {
		std::cout << "Time: " << times[time_index] << std::endl;
		for (size_t i(0); i < v.get_size(); ++i)
			std::cout << std::scientific << std::setprecision(15) << v(i) << std::endl;
		time_index++;
		std::cout << std::endl;
	}
}

static void
test_IO() {	
	decltype(auto) a = TasksIO::read_direct_task_info("..\\Data\\Input\\DirectTaskInfo.txt");
	std::cout << "ewfw";
	//decltype(auto) afe = TasksIO::read_inverse_task_info("wefwe");
	//decltype(auto) receivers_buffer = TasksIO::read_receivers_info("..\\Data\\Input\\Receivers.txt");
}

int main() {
	Tests::s_e_test_constant();
}