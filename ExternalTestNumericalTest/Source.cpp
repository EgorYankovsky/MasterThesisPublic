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

static void 
test_vector_hexahed() {
	// space mesh.
	decltype(auto) mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(
		2, 2, 2,

		std::vector<std::array<double_t, 3>> {
		{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0},
		{0.0, 1.0, 0.0}, {1.0, 1.0, 0.0},

		{0.0, 0.0, 1.0}, {1.0, 0.0, 1.0},
		{0.0, 1.0, 1.0}, {1.0, 1.0, 1.0},
	},

		1,

		std::vector<field3D> {
			{{0, 1, 0, 1, 0, 1}, {1.0, 1.0, 1.0}},
		},

		std::vector<std::pair<size_t, double_t>> {
			{2, 1.0},
		},
		std::vector<std::pair<size_t, double_t>> {
			{2, 1.0},
		},
		std::vector<std::pair<size_t, double_t>> {
			{2, 1.0},
		},

		6,

		std::vector<std::array<size_t, 8>> {
			{1, 1, 0, 1, 0, 1, 0, 0},
			{1, 1, 0, 1, 0, 1, 1, 1},
			{1, 1, 0, 1, 0, 0, 0, 1},
			{1, 1, 0, 1, 1, 1, 0, 1},
			{1, 1, 0, 0, 0, 1, 0, 1},
			{1, 1, 1, 1, 0, 1, 0, 1},
		}
	);
	/*
	decltype(auto) mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(
		4, 4, 2,

		std::vector<std::array<double_t, 3>> {
		{0.0, 0.0, 0.0}, {0.25, 0.0, 0.0}, {0.5, 0.0, 0.0}, {1.0, 0.0, 0.0},
		{0.0, 0.25, 0.0}, {0.25, 0.25, 0.0}, {0.5, 0.25, 0.0}, {1.0, 0.25, 0.0},
		{0.0, 0.5, 0.0}, {0.25, 0.5, 0.0}, {0.5, 0.5, 0.0}, {1.0, 0.5, 0.0},
		{0.0, 1.0, 0.0}, {0.25, 1.0, 0.0}, {0.5, 1.0, 0.0}, {1.0, 1.0, 0.0},
		
		{0.0, 0.0, 1.0}, {0.5, 0.0, 1.0}, {0.75, 0.0, 1.0}, {1.0, 0.0, 1.0},
		{0.0, 0.5, 1.0}, {0.5, 0.5, 1.0}, {0.75, 0.5, 1.0}, {1.0, 0.5, 1.0},
		{0.0, 0.75, 1.0}, {0.5, 0.75, 1.0}, {0.75, 0.75, 1.0}, {1.0, 0.75, 1.0},
		{0.0, 1.0, 1.0}, {0.5, 1.0, 1.0}, {0.75, 1.0, 1.0}, {1.0, 1.0, 1.0},
		},

		1,

		std::vector<field3D> {
			{{0, 3, 0, 3, 0, 1}, {1.0, 1.0, 1.0}},
		},

		std::vector<std::pair<size_t, double_t>> {
			{1, 1.0},
			{1, 1.0},
			{1, 1.0},
		},
		std::vector<std::pair<size_t, double_t>> {
			{1, 1.0},
			{1, 1.0},
			{1, 1.0},
		},
		std::vector<std::pair<size_t, double_t>> {
			{2, 1.0},
		},

		6,

		std::vector<std::array<size_t, 8>> {
			{1, 1, 0, 3, 0, 3, 0, 0},
			{1, 1, 0, 3, 0, 3, 1, 1},
			{1, 1, 0, 3, 0, 0, 0, 1},
			{1, 1, 0, 3, 3, 3, 0, 1},
			{1, 1, 0, 0, 0, 3, 0, 1},
			{1, 1, 3, 3, 0, 3, 0, 1},
		}
	);
	*/
	decltype(auto) mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(*mesh_buffer);
	decltype(auto) mesh = mesh_generator->generate();

	auto right_side = std::make_shared<function3D>([](double_t x, double_t y, double_t z, double_t t) -> vector3D { return vector3D{ 2.0, 2.0, 2.0 }; });
	
	
	std::vector<function3D> bI = { ([](double_t x, double_t y, double_t z, double_t t) -> vector3D {return vector3D{ 2.0, 2.0, 2.0 }; }) };

	// Time parameters
	//auto initial_condition = [](double_t x, double_t y, double_t z, double_t t) -> vector3D { return vector3D{ 2.0, 2.0, 2.0 }; };
	//std::vector<double_t> times = { 0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0 };
	std::vector<double_t> times = { 0.0 };
	//decltype(auto) ptimes = std::make_shared<std::vector<double_t>>(times);
	//decltype(auto) time_scheme = std::make_shared<ImplicitTimeScheme>(ImplicitTimeScheme::create(2));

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

int main() {
	test_vector_hexahed();
	return 0;
}