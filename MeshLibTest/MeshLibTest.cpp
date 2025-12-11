#include "CppUnitTest.h"
#include <MeshHeader.h>
#include <MathematicalObjects.h>
#include <vector>
#include <memory>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MeshLibTest
{
	TEST_CLASS(CylindricalMeshLibTest)
	{
	private:
		double_t accuracy = 1e-8;
		std::shared_ptr<IMeshBuffer> mesh_buffer;
		std::shared_ptr<IMeshGenerator> mesh_generator;
		std::shared_ptr<IMesh> mesh;
	public:
		
		TEST_METHOD_INITIALIZE(TestFixUp)
		{
			std::vector<double_t> r{0.0, 3.0, 6.0, 10.0};
			std::vector<double_t> z{0.0, 3.0, 6.0, 8.0};
			std::vector<std::pair<size_t, double_t>> r_delims{ {2, 1.0}, {2, 1.0}, {3, 1.0} };
			std::vector<std::pair<size_t, double_t>> z_delims{ {2, 1.0}, {2, 1.0}, {1, 1.0} };
			size_t areas_amount = 1;
			std::vector<DescriptionArea2D> areas{
				DescriptionArea2D({0, 3, 0, 1}, 0.1, 0.2, 0.3),
				DescriptionArea2D({0, 2, 1, 3}, 1.0, 2.0, 3.0),
				DescriptionArea2D({2, 3, 1, 3}, 2.0, 4.0, 6.0),
			};
			size_t borders_amount = 4;
			std::vector<std::array<size_t, 6>> borders{
				{1, 1, 0, 3, 0, 0},
				{2, 1, 0, 3, 3, 3},
				{3, 1, 0, 0, 0, 3},
				{1, 2, 3, 3, 0, 3},
			};
			mesh_buffer = std::make_shared<SimpleCylindrical2DBuffer>(r, r_delims, z, z_delims,
																	  areas_amount, areas, 
																	  borders_amount, borders);
			decltype(auto) buf = *std::dynamic_pointer_cast<SimpleCylindrical2DBuffer>(mesh_buffer).get();
			mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator<Rectangle>>(buf);
			mesh = mesh_generator->generate();
		}

		TEST_METHOD(TestPoints)
		{
			std::vector<std::pair<double_t, double_t>> expected_points{
				{0.0, 0.0}, {1.5, 0.0}, {3.0, 0.0}, {4.5, 0.0}, {6.0, 0.0}, {6.0 + 4.0 / 3.0, 0.0}, {6.0 + 8.0 / 3.0, 0.0}, {10.0, 0.0},
				{0.0, 1.5}, {1.5, 1.5}, {3.0, 1.5}, {4.5, 1.5}, {6.0, 1.5}, {6.0 + 4.0 / 3.0, 1.5}, {6.0 + 8.0 / 3.0, 1.5}, {10.0, 1.5},
				{0.0, 3.0}, {1.5, 3.0}, {3.0, 3.0}, {4.5, 3.0}, {6.0, 3.0}, {6.0 + 4.0 / 3.0, 3.0}, {6.0 + 8.0 / 3.0, 3.0}, {10.0, 3.0},
				{0.0, 4.5}, {1.5, 4.5}, {3.0, 4.5}, {4.5, 4.5}, {6.0, 4.5}, {6.0 + 4.0 / 3.0, 4.5}, {6.0 + 8.0 / 3.0, 4.5}, {10.0, 4.5},
				{0.0, 6.0}, {1.5, 6.0}, {3.0, 6.0}, {4.5, 6.0}, {6.0, 6.0}, {6.0 + 4.0 / 3.0, 6.0}, {6.0 + 8.0 / 3.0, 6.0}, {10.0, 6.0},
				{0.0, 8.0}, {1.5, 8.0}, {3.0, 8.0}, {4.5, 8.0}, {6.0, 8.0}, {6.0 + 4.0 / 3.0, 8.0}, {6.0 + 8.0 / 3.0, 8.0}, {10.0, 8.0},
			};
			try {
				decltype(auto) points = mesh->points();
				std::vector<std::shared_ptr<PointRZ>> actual_points{};
				for (auto point_iter = points.begin(); point_iter != points.end(); point_iter++) {
					decltype(auto) p = std::dynamic_pointer_cast<PointRZ>(*point_iter);
					if (!p) {
						Logger::WriteMessage("Failed to convert IPoint to PointRZ");
						Assert::Fail();
					}
					actual_points.push_back(p);
				}

				if (actual_points.size() != expected_points.size()) {
					Logger::WriteMessage("Actual and expected points have different size.");
					Assert::Fail();
				}
				for (size_t i(0); i < actual_points.size(); ++i) {
					if (abs(actual_points[i]->r - expected_points[i].first) >= accuracy) {
						std::ostringstream oss;
						oss << "Failed r coordinates at index " << i << std::endl;
						oss << "Expected: " << expected_points[i].first << std::endl;
						oss << "Actual: " << actual_points[i]->r << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (abs(actual_points[i]->z - expected_points[i].second) >= accuracy) {
						std::ostringstream oss;
						oss << "Failed r coordinates at index " << i << std::endl;
						oss << "Expected: " << expected_points[i].first << std::endl;
						oss << "Actual: " << actual_points[i]->r << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
				}
				Assert::IsTrue(true);
			}
			catch (const std::exception& ex) {
				Logger::WriteMessage(ex.what());
				Assert::Fail();
			}
		}

		TEST_METHOD(TestElements)
		{
			struct TestElement {
				std::vector<size_t> indexes{};
				double_t mu;
				double_t sigma;
				double_t gamma;
				TestElement(const std::vector<size_t>& ind,
					double_t mu, double_t sigma, double_t gamma) {
					indexes = ind;
					this->mu = mu;
					this->sigma = sigma;
					this->gamma = gamma;
				}
				~TestElement() {}
			};
			std::vector<TestElement> expected_areas{
				TestElement({0, 1, 8, 9}, 0.1, 0.2, 0.3),   TestElement({1, 2, 9, 10}, 0.1, 0.2, 0.3), 
				TestElement({2, 3, 10, 11}, 0.1, 0.2, 0.3), TestElement({3, 4, 11, 12}, 0.1, 0.2, 0.3), 
				TestElement({4, 5, 12, 13}, 0.1, 0.2, 0.3), TestElement({5, 6, 13, 14}, 0.1, 0.2, 0.3), 
				TestElement({6, 7, 14, 15}, 0.1, 0.2, 0.3), 

				TestElement({8,   9, 16, 17}, 0.1, 0.2, 0.3), TestElement({ 9, 10, 17, 18}, 0.1, 0.2, 0.3), 
				TestElement({10, 11, 18, 19}, 0.1, 0.2, 0.3), TestElement({11, 12, 19, 20}, 0.1, 0.2, 0.3), 
				TestElement({12, 13, 20, 21}, 0.1, 0.2, 0.3), TestElement({13, 14, 21, 22}, 0.1, 0.2, 0.3), 
				TestElement({14, 15, 22, 23}, 0.1, 0.2, 0.3), 

				TestElement({16, 17, 24, 25}, 1.0, 2.0, 3.0), TestElement({17, 18, 25, 26}, 1.0, 2.0, 3.0), 
				TestElement({18, 19, 26, 27}, 1.0, 2.0, 3.0), TestElement({19, 20, 27, 28}, 1.0, 2.0, 3.0), 
				TestElement({20, 21, 28, 29}, 2.0, 4.0, 6.0), TestElement({21, 22, 29, 30}, 2.0, 4.0, 6.0),
				TestElement({22, 23, 30, 31}, 2.0, 4.0, 6.0), 

				TestElement({24, 25, 32, 33}, 1.0, 2.0, 3.0), TestElement({25, 26, 33, 34}, 1.0, 2.0, 3.0), 
				TestElement({26, 27, 34, 35}, 1.0, 2.0, 3.0), TestElement({27, 28, 35, 36}, 1.0, 2.0, 3.0), 
				TestElement({28, 29, 36, 37}, 2.0, 4.0, 6.0), TestElement({29, 30, 37, 38}, 2.0, 4.0, 6.0),
				TestElement({30, 31, 38, 39}, 2.0, 4.0, 6.0), 

				TestElement({32, 33, 40, 41}, 1.0, 2.0, 3.0), TestElement({33, 34, 41, 42}, 1.0, 2.0, 3.0), 
				TestElement({34, 35, 42, 43}, 1.0, 2.0, 3.0), TestElement({35, 36, 43, 44}, 1.0, 2.0, 3.0), 
				TestElement({36, 37, 44, 45}, 2.0, 4.0, 6.0), TestElement({37, 38, 45, 46}, 2.0, 4.0, 6.0),
				TestElement({38, 39, 46, 47}, 2.0, 4.0, 6.0), 
			};


			try {
				decltype(auto) actual_areas_indexes = mesh->elements_indexes();
				decltype(auto) actual_areas = std::dynamic_pointer_cast<CylindricalMesh<Rectangle>>(mesh)->elements();
				if (actual_areas_indexes.size() != expected_areas.size() ||
					actual_areas_indexes.size() != actual_areas.size()) {
					Logger::WriteMessage("Actual and expected areas have different size.");
					Assert::Fail();
				}

				for (size_t i(0); i < actual_areas.size(); ++i) {
					if (actual_areas_indexes[i].size() != expected_areas[i].indexes.size()) {
						std::ostringstream oss;
						oss << "Actual and expected area with index " << i << " have different size." << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					for (size_t j(0); j < actual_areas_indexes[i].size(); ++j) {
						if (actual_areas_indexes[i][j] != expected_areas[i].indexes[j]) {
							std::ostringstream oss;
							oss << "Failed area with index " << i << std::endl;
							oss << "Expected: ";
							for (const auto& elem : expected_areas[i].indexes) oss << elem << " "; oss << std::endl;
							oss << "Actual: ";
							for (const auto& elem : actual_areas_indexes[i]) oss << elem << " "; oss << std::endl;
							Logger::WriteMessage(oss.str().c_str());
							Assert::Fail();
						}
					}
					if (actual_areas[i].mu() != expected_areas[i].mu) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].mu << std::endl;
						oss << "Actual: " << actual_areas[i].mu() << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (actual_areas[i].sigma() != expected_areas[i].sigma) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].sigma << std::endl;
						oss << "Actual: " << actual_areas[i].sigma() << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (actual_areas[i].gamma() != expected_areas[i].gamma) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].gamma << std::endl;
						oss << "Actual: " << actual_areas[i].gamma() << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
				}
				Assert::IsTrue(true);
			}
			catch (const std::exception& ex) {
				Logger::WriteMessage(ex.what());
				Assert::Fail();
			}
		}

		TEST_METHOD(TestBorders)
		{
			std::vector<std::vector<size_t>> expected_borders{
				{1, 1, 0, 1},
				{1, 1, 1, 2},
				{1, 1, 2, 3},
				{1, 1, 3, 4},
				{1, 1, 4, 5},
				{1, 1, 5, 6},
				{1, 1, 6, 7},

				{2, 1, 40, 41},
				{2, 1, 41, 42},
				{2, 1, 42, 43},
				{2, 1, 43, 44},
				{2, 1, 44, 45},
				{2, 1, 45, 46},
				{2, 1, 46, 47},

				{3, 1,  0,  8},
				{3, 1,  8, 16},
				{3, 1, 16, 24},
				{3, 1, 24, 32},
				{3, 1, 32, 40},

				{1, 2,  7, 15},
				{1, 2, 15, 23},
				{1, 2, 23, 31},
				{1, 2, 31, 39},
				{1, 2, 39, 47},
			};
			try {
				decltype(auto) borders = mesh->borders();
				
				std::vector<std::shared_ptr<Border2D>> actual_borders{};
				for (auto border_iter = borders.begin(); border_iter != borders.end(); border_iter++) {
					decltype(auto) b = std::dynamic_pointer_cast<Border2D>(*border_iter);
					if (!b) {
						Logger::WriteMessage("Failed to convert IBorder to Border2D");
						Assert::Fail();
					}
					actual_borders.push_back(b);
				}
				
				
				
				if (actual_borders.size() != expected_borders.size()) {
					Logger::WriteMessage("Actual and expected borders have different size.");
					Assert::Fail();
				}

				for (size_t i(0); i < actual_borders.size(); ++i) {
					if (expected_borders[i].size() != 4) {
						std::ostringstream oss;
						oss << "Actual and expected borders with index " << i << " have different size." << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					for (size_t j(0); j < expected_borders[i].size(); ++j) {
						if (expected_borders[i][0] != actual_borders[i]->border_type) {
							std::ostringstream oss;
							oss << "Failed border type with index " << i << std::endl;
							oss << "Expected: " << expected_borders[i][0] << std::endl;
							oss << "Actual: " << actual_borders[i]->border_type << std::endl;
							Logger::WriteMessage(oss.str().c_str());
							Assert::Fail();
						}
						if (expected_borders[i][1] != actual_borders[i]->formula_num) {
							std::ostringstream oss;
							oss << "Failed border formula num with index " << i << std::endl;
							oss << "Expected: " << expected_borders[i][1] << std::endl;
							oss << "Actual: " << actual_borders[i]->formula_num << std::endl;
							Logger::WriteMessage(oss.str().c_str());
							Assert::Fail();
						}
						if (expected_borders[i][2] != actual_borders[i]->p1_index) {
							std::ostringstream oss;
							oss << "Failed first point index with index " << i << std::endl;
							oss << "Expected: " << expected_borders[i][2] << std::endl;
							oss << "Actual: " << actual_borders[i]->p1_index << std::endl;
							Logger::WriteMessage(oss.str().c_str());
							Assert::Fail();
						}
						if (expected_borders[i][3] != actual_borders[i]->p2_index) {
							std::ostringstream oss;
							oss << "Failed second point index with index " << i << std::endl;
							oss << "Expected: " << expected_borders[i][3] << std::endl;
							oss << "Actual: " << actual_borders[i]->p2_index << std::endl;
							Logger::WriteMessage(oss.str().c_str());
							Assert::Fail();
						}
					}
				}
			}
			catch (const std::exception& ex) {
				Logger::WriteMessage(ex.what());
				Assert::Fail();
			}

		}
	};
}