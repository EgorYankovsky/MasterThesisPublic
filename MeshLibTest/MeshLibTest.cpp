#include "CppUnitTest.h"
#include <MeshHeader.h>
#include <MathematicalObjects.h>
#include "Include/Splines/CurveSpline.h"
#include <Include/JacobiConverter/Jacobi.h>
#include "Include/MeshWriters.h"
#include <vector>
#include <memory>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MeshLibTest {

	TEST_CLASS(TestElements) {
private:
	double_t _accuracy = 1e-15;
public:

	TEST_METHOD(TestRectangleStiffnessMatrix) {
		std::vector<std::shared_ptr<IPoint>> points = {
			std::make_shared<PointRZ>(0.001, 0.0),
			std::make_shared<PointRZ>(0.002, 0.0),
			std::make_shared<PointRZ>(0.001, 0.1),
			std::make_shared<PointRZ>(0.002, 0.1),
		};
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);


		double_t r0 = p0->r; double_t r1 = p3->r; double_t hr = r1 - r0;
		double_t z0 = p0->z; double_t z1 = p3->z; double_t hz = z1 - z0;
		
		double_t kGr = (r0 + 0.5 * hr) / hr;
		double_t kGz = 1.0 / hz;
		double_t k1Mr = r0 * hr / 6.0; double_t k2Mr = hr * hr / 12.0;
		double_t kMz = hz / 6.0;
		
		double_t mu(1.2566370614 * 1e-6); double_t sigma(0.005); double_t gamma(0.0);

		std::vector<std::vector<double_t>> expected = { {0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0} };

		expected[0][0] = kGr * 1.0 * kMz * 2.0 + (k1Mr * 2.0 + k2Mr * 1.0) * kGz * 1.0;
		expected[0][1] = kGr * -1.0 * kMz * 2.0 + (k1Mr * 1.0 + k2Mr * 1.0) * kGz * 1.0;
		expected[0][2] = kGr * 1.0 * kMz * 1.0 + (k1Mr * 2.0 + k2Mr * 1.0) * kGz * -1.0;
		expected[0][3] = kGr * -1.0 * kMz * 1.0 + (k1Mr * 1.0 + k2Mr * 1.0) * kGz * -1.0;

		expected[1][0] = kGr * -1.0 * kMz * 2.0 + (k1Mr * 1.0 + k2Mr * 1.0) * kGz * 1.0;
		expected[1][1] = kGr * 1.0 * kMz * 2.0 + (k1Mr * 2.0 + k2Mr * 3.0) * kGz * 1.0;
		expected[1][2] = kGr * -1.0 * kMz * 1.0 + (k1Mr * 1.0 + k2Mr * 1.0) * kGz * -1.0;
		expected[1][3] = kGr * 1.0 * kMz * 1.0 + (k1Mr * 2.0 + k2Mr * 3.0) * kGz * -1.0;

		expected[2][0] = kGr * 1.0 * kMz * 1.0 + (k1Mr * 2.0 + k2Mr * 1.0) * kGz * -1.0;
		expected[2][1] = kGr * -1.0 * kMz * 1.0 + (k1Mr * 1.0 + k2Mr * 1.0) * kGz * -1.0;
		expected[2][2] = kGr * 1.0 * kMz * 2.0 + (k1Mr * 2.0 + k2Mr * 1.0) * kGz * 1.0;
		expected[2][3] = kGr * -1.0 * kMz * 2.0 + (k1Mr * 1.0 + k2Mr * 1.0) * kGz * 1.0;

		expected[3][0] = kGr * -1.0 * kMz * 1.0 + (k1Mr * 1.0 + k2Mr * 1.0) * kGz * -1.0;
		expected[3][1] = kGr * 1.0 * kMz * 1.0 + (k1Mr * 2.0 + k2Mr * 3.0) * kGz * -1.0;
		expected[3][2] = kGr * -1.0 * kMz * 2.0 + (k1Mr * 1.0 + k2Mr * 1.0) * kGz * 1.0;
		expected[3][3] = kGr * 1.0 * kMz * 2.0 + (k1Mr * 2.0 + k2Mr * 3.0) * kGz * 1.0;

		for (size_t i(0); i < 4; ++i)
			for (size_t j(0); j < 4; ++j)
				expected[i][j] *= (1.0 / mu);

		try {
			MeshElements::Rectangle rect(mu, gamma, sigma);
			decltype(auto) M = (1.0 / rect.mu()) * rect.generate_stiffness_matrix(points);
			if (expected.size() != M.get_size()) throw std::exception("Wrong matrix sizes.");
			for (size_t i(0); i < 4; ++i) {
				for (size_t j(0); j < 4; ++j) {
					if (abs(expected[i][j] - M(i, j)) / expected[i][j] > _accuracy) {
						std::ostringstream oss;
						oss << "Too large difference of values with indexes " << i << " " << j << " : "
							<< expected[i][j] << " " << M(i, j) << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
				}
			}
			Assert::IsTrue(true);
		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestRectangleStiffnessMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	TEST_METHOD(TestRectangleMassMatrix) {

		std::vector<std::shared_ptr<IPoint>> points = {
			std::make_shared<PointRZ>(0.001, 0.0),
			std::make_shared<PointRZ>(0.002, 0.0),
			std::make_shared<PointRZ>(0.001, 0.1),
			std::make_shared<PointRZ>(0.002, 0.1),
		};
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);


		double_t r0 = p0->r; double_t r1 = p3->r; double_t hr = r1 - r0;
		double_t z0 = p0->z; double_t z1 = p3->z; double_t hz = z1 - z0;
		double_t k1Mr = r0 * hr / 6.0; double_t k2Mr = hr * hr / 12.0;
		double_t kMz = hz / 6.0;
		double_t mu(1.2566370614 * 1e-6); double_t sigma(0.005); double_t gamma(0.0);
		
		std::vector<std::vector<double_t>> expected = { {0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0} };

		expected[0][0] = (k1Mr * 2.0 + k2Mr * 1.0) * kMz * 2.0;
		expected[0][1] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 2.0;
		expected[0][2] = (k1Mr * 2.0 + k2Mr * 1.0) * kMz * 1.0;
		expected[0][3] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 1.0;

		expected[1][0] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 2.0;
		expected[1][1] = (k1Mr * 2.0 + k2Mr * 3.0) * kMz * 2.0;
		expected[1][2] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 1.0;
		expected[1][3] = (k1Mr * 2.0 + k2Mr * 3.0) * kMz * 1.0;

		expected[2][0] = (k1Mr * 2.0 + k2Mr * 1.0) * kMz * 1.0;
		expected[2][1] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 1.0;
		expected[2][2] = (k1Mr * 2.0 + k2Mr * 1.0) * kMz * 2.0;
		expected[2][3] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 2.0;

		expected[3][0] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 1.0;
		expected[3][1] = (k1Mr * 2.0 + k2Mr * 3.0) * kMz * 1.0;
		expected[3][2] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 2.0;
		expected[3][3] = (k1Mr * 2.0 + k2Mr * 3.0) * kMz * 2.0;

		for (size_t i(0); i < 4; ++i)
			for (size_t j(0); j < 4; ++j)
				expected[i][j] *= sigma;
		
		try {
			MeshElements::Rectangle rect(mu, gamma, sigma);
			decltype(auto) M = rect.sigma() * rect.generate_mass_matrix(points);
			if (expected.size() != M.get_size()) throw std::exception("Wrong matrix sizes.");
			for (size_t i(0); i < 4; ++i) {
				for (size_t j(0); j < 4; ++j) {
					if (abs(expected[i][j] - M(i, j)) / expected[i][j] > _accuracy) {
						std::ostringstream oss;
						oss << "Too large difference of values with indexes " << i << " " << j << " : "
							<< expected[i][j] << " " << M(i, j) << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
				}
			}
			Assert::IsTrue(true);
		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestRectangleMassMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	TEST_METHOD(TestRectanglePotentialMatrix) {
		std::vector<std::shared_ptr<IPoint>> points = {
					std::make_shared<PointRZ>(0.001, 0.0),
					std::make_shared<PointRZ>(0.002, 0.0),
					std::make_shared<PointRZ>(0.001, 0.1),
					std::make_shared<PointRZ>(0.002, 0.1),
		};
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);


		double_t r0 = p0->r; double_t r1 = p3->r; double_t hr = r1 - r0;
		double_t z0 = p0->z; double_t z1 = p3->z; double_t hz = z1 - z0;
		double_t d = r0 / hr;
		double_t k1Mr = log(1.0 + 1.0 / d); double_t k2Mr = -d; double_t k3Mr = 0.5;
		double_t kMz = hz / 6.0;
		double_t mu(1.2566370614 * 1e-6); double_t sigma(0.005); double_t gamma(0.0);

		std::vector<std::vector<double_t>> expected = { {0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0},
														{0.0, 0.0, 0.0, 0.0} };

		expected[0][0] = (k1Mr*(1.0 + d)*(1.0 + d) + k2Mr*1.0 + k3Mr*-3.0) * kMz*2.0;
		expected[0][1] = (k1Mr*-d*(1.0 + d) + k2Mr*-1.0 + k3Mr*1.0) * kMz * 2.0;
		expected[0][2] = (k1Mr * (1.0 + d) * (1.0 + d) + k2Mr * 1.0 + k3Mr * -3.0) * kMz * 1.0;
		expected[0][3] = (k1Mr * -d * (1.0 + d) + k2Mr * -1.0 + k3Mr * 1.0) * kMz * 1.0;

		expected[1][0] = (k1Mr * -d*(1.0 + d) + k2Mr*-1.0 + k3Mr*1.0) * kMz * 2.0;
		expected[1][1] = (k1Mr * d * d + k2Mr * 1.0 + k3Mr * 1.0) * kMz * 2.0;
		expected[1][2] = (k1Mr * -d * (1.0 + d) + k2Mr * -1.0 + k3Mr * 1.0) * kMz * 1.0;
		expected[1][3] = (k1Mr * d * d + k2Mr * 1.0 + k3Mr * 1.0) * kMz * 1.0;

		expected[2][0] = (k1Mr * (1.0 + d) * (1.0 + d) + k2Mr * 1.0 + k3Mr * -3.0) * kMz * 1.0;
		expected[2][1] = (k1Mr * -d * (1.0 + d) + k2Mr * -1.0 + k3Mr * 1.0) * kMz * 1.0;
		expected[2][2] = (k1Mr * (1.0 + d) * (1.0 + d) + k2Mr * 1.0 + k3Mr * -3.0) * kMz * 2.0;
		expected[2][3] = (k1Mr * -d * (1.0 + d) + k2Mr * -1.0 + k3Mr * 1.0) * kMz * 2.0;

		expected[3][0] = (k1Mr * -d * (1.0 + d) + k2Mr * -1.0 + k3Mr * 1.0) * kMz * 1.0;
		expected[3][1] = (k1Mr * d * d + k2Mr * 1.0 + k3Mr * 1.0) * kMz * 1.0;
		expected[3][2] = (k1Mr * -d * (1.0 + d) + k2Mr * -1.0 + k3Mr * 1.0) * kMz * 2.0;
		expected[3][3] = (k1Mr * d * d + k2Mr * 1.0 + k3Mr * 1.0) * kMz * 2.0;

		for (size_t i(0); i < 4; ++i)
			for (size_t j(0); j < 4; ++j)
				expected[i][j] *= (1.0 / mu);


		try {
			MeshElements::Rectangle rect(mu, gamma, sigma);
			decltype(auto) M = (1.0 / rect.mu()) * rect.generate_potential_matrix(points);
			if (expected.size() != M.get_size()) throw std::exception("Wrong matrix sizes.");
			for (size_t i(0); i < 4; ++i) {
				for (size_t j(0); j < 4; ++j) {
					if (abs(expected[i][j] - M(i, j)) / expected[i][j] > _accuracy) {
						std::ostringstream oss;
						oss << "Too large difference of values with indexes " << i << " " << j << " : "
							<< expected[i][j] << " " << M(i, j) << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
				}
			}
			Assert::IsTrue(true);
		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestRectanglePotentialMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	TEST_METHOD(TestRectangleVector) {
		std::vector<std::shared_ptr<IPoint>> points = {
							std::make_shared<PointRZ>(0.001, 0.0),
							std::make_shared<PointRZ>(0.002, 0.0),
							std::make_shared<PointRZ>(0.001, 0.1),
							std::make_shared<PointRZ>(0.002, 0.1),
		};
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);


		double_t r0 = p0->r; double_t r1 = p3->r; double_t hr = r1 - r0;
		double_t z0 = p0->z; double_t z1 = p3->z; double_t hz = z1 - z0;
		double_t d = r0 / hr;
		double_t k1Mr = r0 * hr / 6.0; double_t k2Mr = hr * hr / 12.0;
		double_t kMz = hz / 6.0;
		double_t mu(1.2566370614 * 1e-6); double_t sigma(0.005); double_t gamma(0.0);
		double_t t = 0.0025055;

		std::vector<std::vector<double_t>> Mt = { {0.0, 0.0, 0.0, 0.0},
												  {0.0, 0.0, 0.0, 0.0},
												  {0.0, 0.0, 0.0, 0.0},
												  {0.0, 0.0, 0.0, 0.0} };

		Mt[0][0] = (k1Mr * 2.0 + k2Mr * 1.0) * kMz * 2.0;
		Mt[0][1] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 2.0;
		Mt[0][2] = (k1Mr * 2.0 + k2Mr * 1.0) * kMz * 1.0;
		Mt[0][3] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 1.0;

		Mt[1][0] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 2.0;
		Mt[1][1] = (k1Mr * 2.0 + k2Mr * 3.0) * kMz * 2.0;
		Mt[1][2] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 1.0;
		Mt[1][3] = (k1Mr * 2.0 + k2Mr * 3.0) * kMz * 1.0;

		Mt[2][0] = (k1Mr * 2.0 + k2Mr * 1.0) * kMz * 1.0;
		Mt[2][1] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 1.0;
		Mt[2][2] = (k1Mr * 2.0 + k2Mr * 1.0) * kMz * 2.0;
		Mt[2][3] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 2.0;

		Mt[3][0] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 1.0;
		Mt[3][1] = (k1Mr * 2.0 + k2Mr * 3.0) * kMz * 1.0;
		Mt[3][2] = (k1Mr * 1.0 + k2Mr * 1.0) * kMz * 2.0;
		Mt[3][3] = (k1Mr * 2.0 + k2Mr * 3.0) * kMz * 2.0;
		auto test_f = [](double_t r, double_t z, double_t t) -> double_t { return r * r + t * t - z; };

		std::vector<double_t> expected = { 0.0, 0.0, 0.0, 0.0 };
		expected[0] = Mt[0][0] * test_f(r0, z0, t) + Mt[0][1] * test_f(r1, z0, t) + 
					  Mt[0][2] * test_f(r0, z1, t) + Mt[0][3] * test_f(r1, z1, t);
		expected[1] = Mt[1][0] * test_f(r0, z0, t) + Mt[1][1] * test_f(r1, z0, t) + 
					  Mt[1][2] * test_f(r0, z1, t) + Mt[1][3] * test_f(r1, z1, t);
		expected[2] = Mt[2][0] * test_f(r0, z0, t) + Mt[2][1] * test_f(r1, z0, t) + 
					  Mt[2][2] * test_f(r0, z1, t) + Mt[2][3] * test_f(r1, z1, t);
		expected[3] = Mt[3][0] * test_f(r0, z0, t) + Mt[3][1] * test_f(r1, z0, t) + 
					  Mt[3][2] * test_f(r0, z1, t) + Mt[3][3] * test_f(r1, z1, t);
		try {
			MeshElements::Rectangle rect(mu, gamma, sigma);
			decltype(auto) b = rect.generate_vector(points, t, test_f);
			if (expected.size() != b.get_size()) throw std::exception("Wrong matrix sizes.");
			for (size_t i(0); i < 4; ++i) {
				if (abs(expected[i] - b(i)) / expected[i] > _accuracy) {
					std::ostringstream oss;
					oss << "Too large difference of values with index " << i << " : "
						<< expected[i] << " " << b(i) << std::endl;
					Logger::WriteMessage(oss.str().c_str());
					Assert::Fail();
				}
			}
			Assert::IsTrue(true);
		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestRectangleVector:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	TEST_METHOD(TestParallelepipedStiffnessMatrix) {

		std::vector<std::shared_ptr<IPoint>> points = {
					std::make_shared<PointXYZ>(-100.0, -200.0, -300.0),
					std::make_shared<PointXYZ>( 100.0, -200.0, -300.0),
					std::make_shared<PointXYZ>(-100.0,  200.0, -300.0),
					std::make_shared<PointXYZ>( 100.0,  200.0, -300.0),
					std::make_shared<PointXYZ>(-100.0, -200.0,  300.0),
					std::make_shared<PointXYZ>( 100.0, -200.0,  300.0),
					std::make_shared<PointXYZ>(-100.0,  200.0,  300.0),
					std::make_shared<PointXYZ>( 100.0,  200.0,  300.0),
		};
		decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
		decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);

		double_t x0 = p0->x; double_t x1 = p7->x; double_t hx = x1 - x0;
		double_t y0 = p0->y; double_t y1 = p7->y; double_t hy = y1 - y0;
		double_t z0 = p0->z; double_t z1 = p7->z; double_t hz = z1 - z0;
			
		double_t kG11 = (hx * hy) / (6.0 * hz); double_t kG12 = (hx * hz) / (6.0 * hy);
		double_t kG2 = -hz / 6.0;
		double_t kG3 = hy / 6.0;
		double_t kG51 = (hx * hy) / (6.0 * hz); double_t kG52 = (hy * hz) / (6.0 * hx);
		double_t kG6 = -hx / 6.0;
		double_t kG91 = (hx * hz) / (6.0 * hy); double_t kG92 = (hy * hz) / (6.0 * hx);
		double_t mu(1.2566370614 * 1e-6); double_t sigma(0.005); double_t gamma(0.0);

		std::array<std::array<double_t, 4>, 4> G1 = { {{ 2.0,  1.0, -2.0, -1.0},
													   { 1.0,  2.0, -1.0, -2.0},
													   {-2.0, -1.0,  2.0,  1.0},
													   {-1.0, -2.0,  1.0,  2.0}} };

		std::array<std::array<double_t, 4>, 4> G2 = { {{ 2.0, -2.0,  1.0, -1.0},
													   {-2.0,  2.0, -1.0,  1.0},
													   { 1.0, -1.0,  2.0, -2.0},
													   {-1.0,  1.0, -2.0,  2.0}} };

		std::array<std::array<double_t, 4>, 4> G3 = { {{-2.0,  2.0, -1.0,  1.0},
													   {-1.0,  1.0, -2.0,  2.0},
													   { 2.0, -2.0,  1.0, -1.0},
													   { 1.0, -1.0,  2.0, -2.0}} };


		std::vector<std::vector<double_t>> expected = { 
			{kG11 * G1[0][0] + kG12 * G2[0][0], kG11 * G1[0][1] + kG12 * G2[0][1], kG11 * G1[0][2] + kG12 * G2[0][2], kG11 * G1[0][3] + kG12 * G2[0][3],	 kG2 * G2[0][0], kG2 * G2[0][1], kG2 * G2[0][2], kG2 * G2[0][3],	kG3 * G3[0][0], kG3 * G3[0][1], kG3 * G3[0][2], kG3 * G3[0][3]},
			{kG11 * G1[1][0] + kG12 * G2[1][0], kG11 * G1[1][1] + kG12 * G2[1][1], kG11 * G1[1][2] + kG12 * G2[1][2], kG11 * G1[1][3] + kG12 * G2[1][3],	 kG2 * G2[1][0], kG2 * G2[1][1], kG2 * G2[1][2], kG2 * G2[1][3],	kG3 * G3[1][0], kG3 * G3[1][1], kG3 * G3[1][2], kG3 * G3[1][3]},
			{kG11 * G1[2][0] + kG12 * G2[2][0], kG11 * G1[2][1] + kG12 * G2[2][1], kG11 * G1[2][2] + kG12 * G2[2][2], kG11 * G1[2][3] + kG12 * G2[2][3],	 kG2 * G2[2][0], kG2 * G2[2][1], kG2 * G2[2][2], kG2 * G2[2][3],	kG3 * G3[2][0], kG3 * G3[2][1], kG3 * G3[2][2], kG3 * G3[2][3]},
			{kG11 * G1[3][0] + kG12 * G2[3][0], kG11 * G1[3][1] + kG12 * G2[3][1], kG11 * G1[3][2] + kG12 * G2[3][2], kG11 * G1[3][3] + kG12 * G2[3][3],	 kG2 * G2[3][0], kG2 * G2[3][1], kG2 * G2[3][2], kG2 * G2[3][3],	kG3 * G3[3][0], kG3 * G3[3][1], kG3 * G3[3][2], kG3 * G3[3][3]},
			
			
			{kG2 * G2[0][0], kG2 * G2[0][1], kG2 * G2[0][2], kG2 * G2[0][3],	 kG51 * G1[0][0] + kG52 * G2[0][0], kG51 * G1[0][1] + kG52 * G2[0][1], kG51 * G1[0][2] + kG52 * G2[0][2], kG51 * G1[0][3] + kG52 * G2[0][3],	kG6 * G1[0][0], kG6 * G1[0][1], kG6 * G1[0][2], kG6 * G1[0][3],},
			{kG2 * G2[1][0], kG2 * G2[1][1], kG2 * G2[1][2], kG2 * G2[1][3],	 kG51 * G1[1][0] + kG52 * G2[1][0], kG51 * G1[1][1] + kG52 * G2[1][1], kG51 * G1[1][2] + kG52 * G2[1][2], kG51 * G1[1][3] + kG52 * G2[1][3],	kG6 * G1[1][0], kG6 * G1[1][1], kG6 * G1[1][2], kG6 * G1[1][3],},
			{kG2 * G2[2][0], kG2 * G2[2][1], kG2 * G2[2][2], kG2 * G2[2][3],	 kG51 * G1[2][0] + kG52 * G2[2][0], kG51 * G1[2][1] + kG52 * G2[2][1], kG51 * G1[2][2] + kG52 * G2[2][2], kG51 * G1[2][3] + kG52 * G2[2][3],	kG6 * G1[2][0], kG6 * G1[2][1], kG6 * G1[2][2], kG6 * G1[2][3],},
			{kG2 * G2[3][0], kG2 * G2[3][1], kG2 * G2[3][2], kG2 * G2[3][3],	 kG51 * G1[3][0] + kG52 * G2[3][0], kG51 * G1[3][1] + kG52 * G2[3][1], kG51 * G1[3][2] + kG52 * G2[3][2], kG51 * G1[3][3] + kG52 * G2[3][3],	kG6 * G1[3][0], kG6 * G1[3][1], kG6 * G1[3][2], kG6 * G1[3][3],},
			
			
			{kG3 * G3[0][0], kG3 * G3[1][0], kG3 * G3[2][0], kG3 * G3[3][0],	 kG6 * G1[0][0], kG6 * G1[0][1], kG6 * G1[0][2], kG6 * G1[0][3],	kG91 * G1[0][0] + kG92 * G2[0][0], kG91 * G1[0][1] + kG92 * G2[0][1], kG91 * G1[0][2] + kG92 * G2[0][2], kG91 * G1[0][3] + kG92 * G2[0][3],},
			{kG3 * G3[0][1], kG3 * G3[1][1], kG3 * G3[2][1], kG3 * G3[3][1],	 kG6 * G1[1][0], kG6 * G1[1][1], kG6 * G1[1][2], kG6 * G1[1][3],	kG91 * G1[1][0] + kG92 * G2[1][0], kG91 * G1[1][1] + kG92 * G2[1][1], kG91 * G1[1][2] + kG92 * G2[1][2], kG91 * G1[1][3] + kG92 * G2[1][3],},
			{kG3 * G3[0][2], kG3 * G3[1][2], kG3 * G3[2][2], kG3 * G3[3][2],	 kG6 * G1[2][0], kG6 * G1[2][1], kG6 * G1[2][2], kG6 * G1[2][3],	kG91 * G1[2][0] + kG92 * G2[2][0], kG91 * G1[2][1] + kG92 * G2[2][1], kG91 * G1[2][2] + kG92 * G2[2][2], kG91 * G1[2][3] + kG92 * G2[2][3],},
			{kG3 * G3[0][3], kG3 * G3[1][3], kG3 * G3[2][3], kG3 * G3[3][3],	 kG6 * G1[3][0], kG6 * G1[3][1], kG6 * G1[3][2], kG6 * G1[3][3],	kG91 * G1[3][0] + kG92 * G2[3][0], kG91 * G1[3][1] + kG92 * G2[3][1], kG91 * G1[3][2] + kG92 * G2[3][2], kG91 * G1[3][3] + kG92 * G2[3][3],},};

		for (size_t i(0); i < 12; ++i)
			for (size_t j(0); j < 12; ++j)
				expected[i][j] *= (1.0 / mu);

		try {
			MeshElements::Parallelepiped parap(mu, gamma, sigma);
			decltype(auto) M = (1.0 / parap.mu()) * parap.generate_stiffness_matrix(points);
			if (expected.size() != M.get_size()) throw std::exception("Wrong matrix sizes.");
			for (size_t i(0); i < 12; ++i) {
				for (size_t j(0); j < 12; ++j) {
					if (abs(expected[i][j] - M(i, j)) / expected[i][j] > _accuracy) {
						std::ostringstream oss;
						oss << "Too large difference of values with indexes " << i << " " << j << " : "
							<< expected[i][j] << " " << M(i, j) << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
				}
			}
			Assert::IsTrue(true);
		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestParallelepipedStiffnessMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	TEST_METHOD(TestParallelepipedMassMatrix) {

		std::vector<std::shared_ptr<IPoint>> points = {
					std::make_shared<PointXYZ>(-100.0, -200.0, -300.0),
					std::make_shared<PointXYZ>(100.0, -200.0, -300.0),
					std::make_shared<PointXYZ>(-100.0,  200.0, -300.0),
					std::make_shared<PointXYZ>(100.0,  200.0, -300.0),
					std::make_shared<PointXYZ>(-100.0, -200.0,  300.0),
					std::make_shared<PointXYZ>(100.0, -200.0,  300.0),
					std::make_shared<PointXYZ>(-100.0,  200.0,  300.0),
					std::make_shared<PointXYZ>(100.0,  200.0,  300.0),
		};
		decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
		decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);

		double_t x0 = p0->x; double_t x1 = p7->x; double_t hx = x1 - x0;
		double_t y0 = p0->y; double_t y1 = p7->y; double_t hy = y1 - y0;
		double_t z0 = p0->z; double_t z1 = p7->z; double_t hz = z1 - z0;
		double_t mu(1.2566370614 * 1e-6); double_t sigma(0.005); double_t gamma(0.0);
		double_t c = hx * hy * hz / 36.0;

		std::vector<std::vector<double_t>> expected = {
					{4.0 * c, 2.0 * c, 2.0 * c, c,	 0.0, 0.0, 0.0, 0.0,	0.0, 0.0, 0.0, 0.0},
					{2.0 * c, 4.0 * c, c, 2.0 * c,	 0.0, 0.0, 0.0, 0.0,	0.0, 0.0, 0.0, 0.0},
					{2.0 * c, c, 4.0 * c, 2.0 * c,	 0.0, 0.0, 0.0, 0.0,	0.0, 0.0, 0.0, 0.0},
					{c, 2.0 * c, 2.0 * c, 4.0 * c,	 0.0, 0.0, 0.0, 0.0,	0.0, 0.0, 0.0, 0.0},


					{0.0, 0.0, 0.0, 0.0,	 4.0 * c, 2.0 * c, 2.0 * c, c,	0.0, 0.0, 0.0, 0.0,},
					{0.0, 0.0, 0.0, 0.0,	 2.0 * c, 4.0 * c, c, 2.0 * c,	0.0, 0.0, 0.0, 0.0,},
					{0.0, 0.0, 0.0, 0.0,	 2.0 * c, c, 4.0 * c, 2.0 * c,	0.0, 0.0, 0.0, 0.0,},
					{0.0, 0.0, 0.0, 0.0,	 c, 2.0 * c, 2.0 * c, 4.0 * c,	0.0, 0.0, 0.0, 0.0,},


					{0.0, 0.0, 0.0, 0.0,	 0.0, 0.0, 0.0, 0.0,	4.0 * c, 2.0 * c, 2.0 * c, c},
					{0.0, 0.0, 0.0, 0.0,	 0.0, 0.0, 0.0, 0.0,	2.0 * c, 4.0 * c, c, 2.0 * c},
					{0.0, 0.0, 0.0, 0.0,	 0.0, 0.0, 0.0, 0.0,	2.0 * c, c, 4.0 * c, 2.0 * c},
					{0.0, 0.0, 0.0, 0.0,	 0.0, 0.0, 0.0, 0.0,	c, 2.0 * c, 2.0 * c, 4.0 * c}};

		for (size_t i(0); i < 12; ++i)
			for (size_t j(0); j < 12; ++j)
				expected[i][j] *= sigma;

		try {
			MeshElements::Parallelepiped parap(mu, gamma, sigma);
			decltype(auto) M = parap.sigma() * parap.generate_mass_matrix(points);
			if (expected.size() != M.get_size()) throw std::exception("Wrong matrix sizes.");
			for (size_t i(0); i < 12; ++i) {
				for (size_t j(0); j < 12; ++j) {
					if (abs(expected[i][j] - M(i, j)) / expected[i][j] > _accuracy) {
						std::ostringstream oss;
						oss << "Too large difference of values with indexes " << i << " " << j << " : "
							<< expected[i][j] << " " << M(i, j) << std::endl;
						oss << "Abs difference: " << abs(expected[i][j] - M(i, j)) << std::endl;
						oss << "Rel difference: " << abs(expected[i][j] - M(i, j)) / expected[i][j] << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
				}
			}
			Assert::IsTrue(true);
		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestParallelepipedMassMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	BEGIN_TEST_METHOD_ATTRIBUTE(TestParallelepipedPotentialMatrix)
		TEST_IGNORE()
	END_TEST_METHOD_ATTRIBUTE()
	TEST_METHOD(TestParallelepipedPotentialMatrix) {
		std::vector<std::shared_ptr<IPoint>> points = {
			std::make_shared<PointXYZ>(-100.0, -200.0, -300.0),
			std::make_shared<PointXYZ>(100.0, -200.0, -300.0),
			std::make_shared<PointXYZ>(-100.0,  200.0, -300.0),
			std::make_shared<PointXYZ>(100.0,  200.0, -300.0),
			std::make_shared<PointXYZ>(-100.0, -200.0,  300.0),
			std::make_shared<PointXYZ>(100.0, -200.0,  300.0),
			std::make_shared<PointXYZ>(-100.0,  200.0,  300.0),
			std::make_shared<PointXYZ>(100.0,  200.0,  300.0),
		};
		double_t mu(1.2566370614 * 1e-6); double_t sigma(0.005); double_t gamma(0.0);
		try {
			MeshElements::Parallelepiped parap(mu, gamma, sigma);
			//Assert::ExpectException<std::exception>(parap.generate_stiffness_matrix());
		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestParallelepipedPotentialMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	TEST_METHOD(TestParallelepipedVector) {
		std::vector<std::shared_ptr<IPoint>> points = {
					std::make_shared<PointXYZ>(-100.0, -200.0, -300.0),
					std::make_shared<PointXYZ>(100.0, -200.0, -300.0),
					std::make_shared<PointXYZ>(-100.0,  200.0, -300.0),
					std::make_shared<PointXYZ>(100.0,  200.0, -300.0),
					std::make_shared<PointXYZ>(-100.0, -200.0,  300.0),
					std::make_shared<PointXYZ>(100.0, -200.0,  300.0),
					std::make_shared<PointXYZ>(-100.0,  200.0,  300.0),
					std::make_shared<PointXYZ>(100.0,  200.0,  300.0),
		};
		decltype(auto) p0 = std::dynamic_pointer_cast<PointXYZ>(points[0]);
		decltype(auto) p7 = std::dynamic_pointer_cast<PointXYZ>(points[7]);

		double_t x0 = p0->x; double_t x1 = p7->x; double_t hx = x1 - x0;
		double_t y0 = p0->y; double_t y1 = p7->y; double_t hy = y1 - y0;
		double_t z0 = p0->z; double_t z1 = p7->z; double_t hz = z1 - z0;
		
		double_t xm = 0.5 * (x1 + x0); double_t ym = 0.5 * (y1 + y0); double_t zm = 0.5 * (z1 + z0);
		
		double_t mu(1.2566370614 * 1e-6); double_t sigma(0.005); double_t gamma(0.0);
		double_t c = hx * hy * hz / 36.0;
		double_t t = 0.02056;

		std::vector<std::vector<double_t>> Mt = {
			{4.0 * c, 2.0 * c, 2.0 * c, c,	 0.0, 0.0, 0.0, 0.0,	0.0, 0.0, 0.0, 0.0},
			{2.0 * c, 4.0 * c, c, 2.0 * c,	 0.0, 0.0, 0.0, 0.0,	0.0, 0.0, 0.0, 0.0},
			{2.0 * c, c, 4.0 * c, 2.0 * c,	 0.0, 0.0, 0.0, 0.0,	0.0, 0.0, 0.0, 0.0},
			{c, 2.0 * c, 2.0 * c, 4.0 * c,	 0.0, 0.0, 0.0, 0.0,	0.0, 0.0, 0.0, 0.0},


			{0.0, 0.0, 0.0, 0.0,	 4.0 * c, 2.0 * c, 2.0 * c, c,	0.0, 0.0, 0.0, 0.0,},
			{0.0, 0.0, 0.0, 0.0,	 2.0 * c, 4.0 * c, c, 2.0 * c,	0.0, 0.0, 0.0, 0.0,},
			{0.0, 0.0, 0.0, 0.0,	 2.0 * c, c, 4.0 * c, 2.0 * c,	0.0, 0.0, 0.0, 0.0,},
			{0.0, 0.0, 0.0, 0.0,	 c, 2.0 * c, 2.0 * c, 4.0 * c,	0.0, 0.0, 0.0, 0.0,},


			{0.0, 0.0, 0.0, 0.0,	 0.0, 0.0, 0.0, 0.0,	4.0 * c, 2.0 * c, 2.0 * c, c},
			{0.0, 0.0, 0.0, 0.0,	 0.0, 0.0, 0.0, 0.0,	2.0 * c, 4.0 * c, c, 2.0 * c},
			{0.0, 0.0, 0.0, 0.0,	 0.0, 0.0, 0.0, 0.0,	2.0 * c, c, 4.0 * c, 2.0 * c},
			{0.0, 0.0, 0.0, 0.0,	 0.0, 0.0, 0.0, 0.0,	c, 2.0 * c, 2.0 * c, 4.0 * c} };

		auto test_f = [](double_t x, double_t y, double_t z, double_t t) -> MeshElements::vector3D { return MeshElements::vector3D{ y * z - t,
																										x * z + t * t,
																										x / y * t + t};};

		std::vector<double_t> vec_f = {
			test_f(xm, y0, z0, t)[0],
			test_f(xm, y1, z0, t)[0],
			test_f(xm, y0, z1, t)[0],
			test_f(xm, y1, z1, t)[0],

			test_f(x0, ym, z0, t)[1],
			test_f(x1, ym, z0, t)[1],
			test_f(x0, ym, z1, t)[1],
			test_f(x1, ym, z1, t)[1],

			test_f(x0, y0, zm, t)[2],
			test_f(x1, y0, zm, t)[2],
			test_f(x0, y1, zm, t)[2],
			test_f(x1, y1, zm, t)[2],
		};

		std::vector<double_t> expected = { };

		for (size_t i(0); i < 12; ++i) {
			double_t sum = 0.0;
			for (size_t j(0); j < 12; ++j)
				sum += Mt[i][j] * vec_f[j];
			expected.push_back(sum);
		}

		try {
			MeshElements::Parallelepiped parap(mu, gamma, sigma);
			decltype(auto) b = parap.generate_vector(points, t, test_f);
			if (expected.size() != b.get_size()) throw std::exception("Wrong matrix sizes.");
			for (size_t i(0); i < 4; ++i) {
				if (abs(expected[i] - b(i)) / expected[i] > _accuracy) {
					std::ostringstream oss;
					oss << "Too large difference of values with index " << i << " : "
						<< expected[i] << " " << b(i) << std::endl;
					Logger::WriteMessage(oss.str().c_str());
					Assert::Fail();
				}
			}
			Assert::IsTrue(true);
		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestParallelepipedVector:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	BEGIN_TEST_METHOD_ATTRIBUTE(TestHexahedronStiffnessMatrix)
		TEST_IGNORE()
		END_TEST_METHOD_ATTRIBUTE()
		TEST_METHOD(TestHexahedronStiffnessMatrix) {
		std::vector<std::vector<double_t>> expected = { {},
														{},
														{},
														{} };
		try {

		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestHexahedronStiffnessMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	BEGIN_TEST_METHOD_ATTRIBUTE(TestHexahedronMassMatrix)
		TEST_IGNORE()
		END_TEST_METHOD_ATTRIBUTE()
		TEST_METHOD(TestHexahedronMassMatrix) {
		std::vector<std::vector<double_t>> expected = { {},
														{},
														{},
														{} };
		try {

		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestHexahedronMassMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	BEGIN_TEST_METHOD_ATTRIBUTE(TestHexahedronPotentialMatrix)
		TEST_IGNORE()
		END_TEST_METHOD_ATTRIBUTE()
		TEST_METHOD(TestHexahedronPotentialMatrix) {
		std::vector<std::vector<double_t>> expected = { {},
														{},
														{},
														{} };
		try {

		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestHexahedronPotentialMatrix:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}

	BEGIN_TEST_METHOD_ATTRIBUTE(TestHexahedronVector)
		TEST_IGNORE()
		END_TEST_METHOD_ATTRIBUTE()
		TEST_METHOD(TestHexahedronVector) {
		std::vector<std::vector<double_t>> expected = { {},
														{},
														{},
														{} };
		try {

		}
		catch (const std::exception& ex) {
			std::ostringstream oss;
			oss << "Some unexpected exception raised during test TestHexahedronVector:" << ex.what() << std::endl;
			Logger::WriteMessage(oss.str().c_str());
			Assert::Fail();
		}
	}
	};

	TEST_CLASS(TestJacobi) {
private:
	double_t accuracy = 1e-8;
	std::array<double_t, 8> x{0.0, 5.0, 0.0, 5.0, 0.0, 5.0, 0.0, 5.0};
	std::array<double_t, 8> y{1.0, 0.0, 5.0, 6.0, 1.0, 0.0, 5.0, 6.0};
	std::array<double_t, 8> z{1.0, 0.0, 1.0, 0.0, 5.0, 6.0, 5.0, 6.0};
public:

	TEST_METHOD(GaussSolverTest) {
		matrix3x3 A = { {{1.0, 2.0, 3.0},
						 {4.0, 5.0, 4.0},
						 {3.0, 2.0, 1.0},} };
		vector3 b = { 17.0, 49.0, 31.0 };
		vector3 expected_x = {9.0, 1.0, 2.0};
		vector3 actual_x;
		try {
			solve_gauss(A, b, actual_x);
			for (size_t i(0); i < actual_x.size(); ++i)
				if (abs(expected_x[i] - actual_x[i]) > accuracy) {
					std::ostringstream oss;
					oss << "Too large difference between actual and expected solutions with index " << i << std::endl;
					oss << "Exected: " << expected_x[i] << std::endl;
					oss << "Actual: " << actual_x[i] << std::endl;
					Logger::WriteMessage(oss.str().c_str());
					Assert::Fail();
				}
			Assert::IsTrue(true);
		}
		catch (const std::exception& ex) {
			Logger::WriteMessage(ex.what());
			Assert::Fail();
		}
	}

	TEST_METHOD(PointInsideTest) {
		try {
			double_t px = 3.0;
			double_t py = 2.0;
			double_t pz = 1.0;
			decltype(auto) local_vars = find_eps_nu_khi(x, y, z, pz, py, pz);
			for (const auto& var : local_vars)
				if (abs(var) >= 1.0) {
					std::ostringstream oss;
					oss << "Point is out of area, but must stay inside." << std::endl;
					for (const auto& var : local_vars) oss << var << " "; oss << std::endl;
					Logger::WriteMessage(oss.str().c_str());
					Assert::Fail();
				}
		}
		catch (const std::exception& ex) {
			Logger::WriteMessage(ex.what());
			Assert::Fail();
		}
	}

	TEST_METHOD(PointOutsideTest) {
		try {
			uint8_t out_amount(0);
			double_t px = 6.0;
			double_t py = 2.0;
			double_t pz = 6.0;
			decltype(auto) local_vars = find_eps_nu_khi(x, y, z, pz, py, pz);
			for (const auto& var : local_vars) if (abs(var) > 1.0) out_amount++;
			if (out_amount == 0) {
				std::ostringstream oss;
				oss << "Point is inside of area, but must stay outside." << std::endl;
				for (const auto& var : local_vars) oss << var << " "; oss << std::endl;
				Logger::WriteMessage(oss.str().c_str());
				Assert::Fail();
			}
		}
		catch (const std::exception& ex) {
			Logger::WriteMessage(ex.what());
			Assert::Fail();
		}
	}

	};

	TEST_CLASS(CurveSplineTest) {
	private:
		double_t _accuracy;
		std::vector<std::shared_ptr<IPoint>> _points;
		std::vector<std::array<double_t, 3>> _expected_deriv;
		std::vector<double_t> _expected_t;
	public:
		TEST_METHOD_INITIALIZE(TextFixUp) {
			_accuracy = 1e-8;
			_points = {
				std::make_shared<PointXYZ>( 1.0,      0.0,     0.8),
				std::make_shared<PointXYZ>( 0.61872,  0.61872, 0.7),
				std::make_shared<PointXYZ>( 0.0,      0.75,    0.6),
				std::make_shared<PointXYZ>(-0.44194,  0.44194, 0.5),
				std::make_shared<PointXYZ>(-0.5,      0.0,     0.4),
				std::make_shared<PointXYZ>(-0.26517, -0.26517, 0.3),
				std::make_shared<PointXYZ>( 0.0,     -0.25,    0.2),
				std::make_shared<PointXYZ>( 0.08839, -0.08839, 0.1),
				std::make_shared<PointXYZ>( 0.0,      0.0,     0.0)
			};
			_expected_t = {
				0.0, 0.2157542482344633,
				0.4040800436108921, 0.565221011623062,
				0.699570004884208, 0.8078125376843254,
				0.8912789958506288, 0.9529208205874184,
				1.0
			};
			_expected_deriv = {
				{-2.577809020768629,   1.7087290911901563, -0.49953355706684976},
				{-2.577809020768629,   1.7087290911901563, -0.49953355706684976},
				{-2.9928568568008362, -0.7087960192308993, -0.5792688650269229},
				{-1.4826208093340765, -2.6630774353247206, -0.6880628095398618},
				{ 1.0086484166923904, -2.8244514411126724, -0.8437502547323521},
				{ 2.7383249913293115, -0.9639668627695784, -1.0786894286970838},
				{ 2.1743685208762424,  1.5852458715803408, -1.4420801283184836},
				{-0.4435463761966628,  2.199770554798087,  -1.9067854026126283},
				{-0.4435463761966628,  2.199770554798087,  -1.9067854026126283}
			};
		}

		TEST_METHOD(TestCurveSplinegenerationT) {
			decltype(auto) actual_t = generate_t(_points);
			if (actual_t.size() != _expected_t.size()) {
				Logger::WriteMessage("Actual and expected sizes of t aren't equal.");
				Assert::Fail();
			}
			for (size_t i(0); i < actual_t.size(); ++i) {
				if (abs(actual_t[i] - _expected_t[i]) >= _accuracy) {
					std::ostringstream oss;
					oss << "Actual and expected parameters t with index " <<
						i << " are too different" << std::endl;
					oss << "Actual: " << actual_t[i] << std::endl;
					oss << "Expected: " << _expected_t[i] << std::endl;
					Logger::WriteMessage(oss.str().c_str());
					Assert::Fail();
				}
			}
			Assert::IsTrue(true);
		}
		
		TEST_METHOD(TestCurveSplinegenerationDerivatives) {
			try {
				decltype(auto) t = generate_t(_points);
				decltype(auto) actual_der = generate_deriv(_points, t);
				if (actual_der.size() != _expected_deriv.size()) {
					std::ostringstream oss;
					oss << "Actual and expected sizes of t aren't equal." << std::endl;
					oss << "Expected: " << _expected_deriv.size() << std::endl;
					oss << "Actual: " << actual_der.size() << std::endl;
					Logger::WriteMessage(oss.str().c_str());
					Assert::Fail();
				}
				for (size_t i(0); i < _expected_deriv.size(); ++i) {
					if (abs(actual_der[i][0] - _expected_deriv[i][0]) >= _accuracy ||
						abs(actual_der[i][1] - _expected_deriv[i][1]) >= _accuracy ||
						abs(actual_der[i][2] - _expected_deriv[i][2]) >= _accuracy) {
						std::ostringstream oss;
						oss << "Actual and expected parameters derivatives with index " <<
							i << " are too different" << std::endl;
						oss << "Actual: " << actual_der[i][0] << " "
							<< actual_der[i][1] << " "
							<< actual_der[i][2] << std::endl;
						oss << "Expected: " << _expected_deriv[i][0] << " "
							<< _expected_deriv[i][1] << " "
							<< _expected_deriv[i][2] << std::endl;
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

		TEST_METHOD(TestCurveSplineLineFunction) {
			try {
				decltype(auto) t = generate_t(_points);
				decltype(auto) deriv = generate_deriv(_points, t);
				decltype(auto) spline = CurveSpline::create(_points, deriv, t);
				for (size_t i(0); i < t.size(); ++i) {
					decltype(auto) actual_pnt = std::dynamic_pointer_cast<PointXYZ>(_points[i]);
					decltype(auto) expected_pnt = spline.count(t[i]);
					if (abs(expected_pnt->x - actual_pnt->x) >= _accuracy ||
						abs(expected_pnt->y - actual_pnt->y) >= _accuracy ||
						abs(expected_pnt->z - actual_pnt->z) >= _accuracy) {
						std::ostringstream oss;
						oss << "Actual and expected points with index " <<
						  i << " are too different" << std::endl;
						oss << "Actual: " << actual_pnt->x << " "
										  << actual_pnt->y << " "
										  << actual_pnt->z << std::endl;
						oss << "Expected: " << expected_pnt->x << " "
											<< expected_pnt->y << " "
											<< expected_pnt->z << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
				}
			}
			catch (const std::exception& ex) {
				Logger::WriteMessage(ex.what());
				Assert::Fail();
			}
		}
	};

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
			std::vector<field2D> areas{
				{{0, 3, 0, 1}, {0.1, 0.2, 0.3}},
				{{0, 2, 1, 3}, {1.0, 2.0, 3.0}},
				{{2, 3, 1, 3}, {2.0, 4.0, 6.0}},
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
			mesh_generator = std::make_shared<SimpleCylindrical2DMeshGenerator>(buf);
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
				decltype(auto) actual_areas = std::dynamic_pointer_cast<CylindricalMesh>(mesh)->elements();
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
					if (actual_areas[i]->mu() != expected_areas[i].mu) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].mu << std::endl;
						oss << "Actual: " << actual_areas[i]->mu() << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (actual_areas[i]->sigma() != expected_areas[i].sigma) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].sigma << std::endl;
						oss << "Actual: " << actual_areas[i]->sigma() << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (actual_areas[i]->gamma() != expected_areas[i].gamma) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].gamma << std::endl;
						oss << "Actual: " << actual_areas[i]->gamma() << std::endl;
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

	TEST_CLASS(SimpleCartesianMeshLibTest)
	{
	private:
		double_t accuracy = 1e-8;
		std::shared_ptr<IMeshBuffer> mesh_buffer;
		std::shared_ptr<IMeshGenerator> mesh_generator;
		std::shared_ptr<IMesh> mesh;
	public:

		TEST_METHOD_INITIALIZE(TestFixUp)
		{
			std::vector<double_t> x{ 0.0, 2.0, 5.0 };
			std::vector<double_t> y{ 0.0, 2.0, 5.0 };
			std::vector<double_t> z{ 0.0, 2.0, 5.0 };
			std::vector<std::pair<size_t, double_t>> x_delims{ {1, 1.0}, {1, 1.0} };
			std::vector<std::pair<size_t, double_t>> y_delims{ {1, 1.0}, {1, 1.0} };
			std::vector<std::pair<size_t, double_t>> z_delims{ {1, 1.0}, {1, 1.0} };
			size_t areas_amount = 1;
			std::vector<field3D> areas{
				{{0, 2, 0, 2, 0, 1}, {0.1, 0.2, 0.3}},
				{{0, 1, 0, 2, 1, 2}, {1.1, 2.2, 3.3}},
				{{1, 2, 0, 2, 1, 2}, {3.1, 2.2, 1.3}},
			};
			size_t borders_amount = 6;
			std::vector<std::array<size_t, 8>> borders{
				{1, 1, 0, 2, 0, 2, 0, 0},
				{1, 1, 0, 2, 0, 2, 2, 2},
				{1, 1, 0, 2, 0, 0, 0, 2},
				{1, 1, 0, 2, 2, 2, 0, 2},
				{1, 1, 0, 0, 0, 2, 0, 2},
				{1, 1, 2, 2, 0, 2, 0, 2},
			};

			mesh_buffer = std::make_shared<SimpleCartesian3DBuffer>(x, x_delims, y, y_delims, z, z_delims,
																	areas_amount, areas,
																	borders_amount, borders);
			decltype(auto) buf = *std::dynamic_pointer_cast<SimpleCartesian3DBuffer>(mesh_buffer).get();
			mesh_generator = std::make_shared<SimpleCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
		}

		TEST_METHOD(TestPoints)
		{
			std::vector<std::array<double_t, 3>> expected_points{
				{ 0.0, 0.0, 0.0 }, { 2.0, 0.0, 0.0 }, { 5.0, 0.0, 0.0 },
				{ 0.0, 2.0, 0.0 }, { 2.0, 2.0, 0.0 }, { 5.0, 2.0, 0.0 },
				{ 0.0, 5.0, 0.0 }, { 2.0, 5.0, 0.0 }, { 5.0, 5.0, 0.0 },

				{ 0.0, 0.0, 2.0 }, { 2.0, 0.0, 2.0 }, { 5.0, 0.0, 2.0 },
				{ 0.0, 2.0, 2.0 }, { 2.0, 2.0, 2.0 }, { 5.0, 2.0, 2.0 },
				{ 0.0, 5.0, 2.0 }, { 2.0, 5.0, 2.0 }, { 5.0, 5.0, 2.0 },
				
				{ 0.0, 0.0, 5.0 }, { 2.0, 0.0, 5.0 }, { 5.0, 0.0, 5.0 },
				{ 0.0, 2.0, 5.0 }, { 2.0, 2.0, 5.0 }, { 5.0, 2.0, 5.0 },
				{ 0.0, 5.0, 5.0 }, { 2.0, 5.0, 5.0 }, { 5.0, 5.0, 5.0 }
			};

			try {
				decltype(auto) points = mesh->points();
				std::vector<std::shared_ptr<PointXYZ>> actual_points{};
				for (auto point_iter = points.begin(); point_iter != points.end(); point_iter++) {
					decltype(auto) p = std::dynamic_pointer_cast<PointXYZ>(*point_iter);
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
					if (abs(actual_points[i]->x - expected_points[i][0]) >= accuracy) {
						std::ostringstream oss;
						oss << "Failed x coordinates at index " << i << std::endl;
						oss << "Expected: " << expected_points[i][0] << std::endl;
						oss << "Actual: " << actual_points[i]->x << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (abs(actual_points[i]->y - expected_points[i][1]) >= accuracy) {
						std::ostringstream oss;
						oss << "Failed y coordinates at index " << i << std::endl;
						oss << "Expected: " << expected_points[i][1] << std::endl;
						oss << "Actual: " << actual_points[i]->y << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (abs(actual_points[i]->z - expected_points[i][2]) >= accuracy) {
						std::ostringstream oss;
						oss << "Failed z coordinates at index " << i << std::endl;
						oss << "Expected: " << expected_points[i][2] << std::endl;
						oss << "Actual: " << actual_points[i]->z << std::endl;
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
					double_t mu, double_t gamma, double_t sigma) {
					indexes = ind;
					this->mu = mu;
					this->sigma = sigma;
					this->gamma = gamma;
				}
				~TestElement() {}
			};

			std::vector<TestElement> expected_areas{
				TestElement({0, 2, 3, 5, 12, 13, 15, 16, 21, 23, 24, 26}, 0.1, 0.2, 0.3),  
				TestElement({1, 3, 4, 6, 13, 14, 16, 17, 22, 24, 25, 27}, 0.1, 0.2, 0.3),
				TestElement({5, 7, 8, 10, 15, 16, 18, 19, 26, 28, 29, 31}, 0.1, 0.2, 0.3),
				TestElement({6, 8, 9, 11, 16, 17, 19, 20, 27, 29, 30, 32}, 0.1, 0.2, 0.3),

				TestElement({21, 23, 24, 26, 33, 34, 36, 37, 42, 44, 45, 47}, 1.1, 2.2, 3.3),
				TestElement({22, 24, 25, 27, 34, 35, 37, 38, 43, 45, 46, 48}, 3.1, 2.2, 1.3),
				TestElement({26, 28, 29, 31, 36, 37, 39, 40, 47, 49, 50, 52}, 1.1, 2.2, 3.3),
				TestElement({27, 29, 30, 32, 37, 38, 40, 41, 48, 50, 51, 53}, 3.1, 2.2, 1.3),
			};

			try {
				decltype(auto) actual_areas_indexes = mesh->elements_indexes();
				decltype(auto) actual_areas = std::dynamic_pointer_cast<CartesianMesh>(mesh)->elements();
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
					if (actual_areas[i]->mu() != expected_areas[i].mu) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].mu << std::endl;
						oss << "Actual: " << actual_areas[i]->mu() << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (actual_areas[i]->sigma() != expected_areas[i].sigma) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].sigma << std::endl;
						oss << "Actual: " << actual_areas[i]->sigma() << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
					if (actual_areas[i]->gamma() != expected_areas[i].gamma) {
						std::ostringstream oss;
						oss << "Failed area with index " << i << std::endl;
						oss << "Expected: " << expected_areas[i].gamma << std::endl;
						oss << "Actual: " << actual_areas[i]->gamma() << std::endl;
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
		
		TEST_METHOD(TestEdges)
		{
			std::vector<std::pair<size_t, size_t>> expected_edges{
			{ 0, 1}, { 1, 2},
			{ 0, 3}, { 1, 4}, { 2, 5},
			{ 3, 4}, { 4, 5},
			{ 3, 6}, { 4, 7}, { 5, 8},
			{ 6, 7}, { 7, 8},
			{ 0, 9}, { 1, 10}, { 2, 11},
			{ 3, 12}, { 4, 13},
			{ 5, 14}, { 6, 15},	{ 7, 16},
			{ 8, 17}, { 9, 10},
			{ 10, 11}, { 9, 12}, { 10, 13},
			{ 11, 14}, { 12, 13},
			{ 13, 14}, { 12, 15}, { 13, 16},
			{ 14, 17}, { 15, 16},
			{ 16, 17 }, { 9, 18}, { 10, 19},
			{ 11, 20}, { 12, 21},
			{ 13, 22}, { 14, 23}, { 15, 24},
			{ 16, 25}, { 17, 26},
			{ 18, 19}, { 19, 20}, { 18, 21},
			{ 19, 22}, { 20, 23},
			{ 21, 22}, { 22, 23}, { 21, 24},
			{ 22, 25}, { 23, 26},
			{ 24, 25}, { 25, 26},
			};
			try {
				decltype(auto) actual_edges = mesh->edges();
				if (actual_edges.size() != expected_edges.size()) {
					Logger::WriteMessage("Actual and expected edges have different size.");
					Assert::Fail();
				}

				for (size_t i(0); i < actual_edges.size(); ++i) {
					if (expected_edges[i].first != actual_edges[i].p1_index ||
						expected_edges[i].second != actual_edges[i].p2_index) {
						std::ostringstream oss;
						oss << "Wrong edges with index " << i << std::endl;
						oss << "Expected: " << expected_edges[i].first << " " << expected_edges[i].second << std::endl;
						oss << "Actual: " << actual_edges[i].p1_index << " " << actual_edges[i].p2_index << std::endl;
					}
				}
			}
			catch (const std::exception& ex) {
				Logger::WriteMessage(ex.what());
				Assert::Fail();
			}
		}
		
		TEST_METHOD(TestBorders)
		{
			std::vector<std::vector<size_t>> expected_borders = {
				{ 1, 1,  0,  2,  3,  5},
				{ 1, 1,  1,  3,  4,  6},
				{ 1, 1,  5,  7,  8, 10},
				{ 1, 1,  6,  8,  9, 11},
				
				{ 1, 1,  0, 12, 13, 21},
				{ 1, 1,  1, 13, 14, 22},
				{ 1, 1, 21, 33, 34, 42},
				{ 1, 1, 22, 34, 35, 43},

				{ 1, 1,  2, 12, 15, 23},
				{ 1, 1,  7, 15, 18, 28},
				{ 1, 1, 23, 33, 36, 44},
				{ 1, 1, 28, 36, 39, 49},
				
				{ 1, 1, 42, 44, 45, 47},
				{ 1, 1, 43, 45, 46, 48},
				{ 1, 1, 47, 49, 50, 52},
				{ 1, 1, 48, 50, 51, 53},
				
				{ 1, 1,  4, 14, 17, 25},
				{ 1, 1,  9, 17, 20, 30},
				{ 1, 1, 25, 35, 38, 46},
				{ 1, 1, 30, 38, 41, 51},
				
				{ 1, 1, 10, 18, 19, 31},
				{ 1, 1, 11, 19, 20, 32},
				{ 1, 1, 31, 39, 40, 52},
				{ 1, 1, 32, 40, 41, 53},
			};

			try {
				decltype(auto) borders = mesh->borders();

				std::vector<std::shared_ptr<Border3D>> actual_borders{};
				for (auto border_iter = borders.begin(); border_iter != borders.end(); border_iter++) {
					decltype(auto) b = std::dynamic_pointer_cast<Border3D>(*border_iter);
					if (!b) {
						Logger::WriteMessage("Failed to convert IBorder to Border3D");
						Assert::Fail();
					}
					actual_borders.push_back(b);
				}

				if (actual_borders.size() != expected_borders.size()) {
					Logger::WriteMessage("Actual and expected borders have different size.");
					Assert::Fail();
				}

				for (size_t i(0); i < actual_borders.size(); ++i) {
					if (expected_borders[i].size() != actual_borders[i]->surface_indexes.size() + 2) {
						std::ostringstream oss;
						oss << "Actual and expected borders with index " << i << " have different size." << std::endl;
						Logger::WriteMessage(oss.str().c_str());
						Assert::Fail();
					}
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

					for (size_t k(0); k < actual_borders[i]->surface_indexes.size(); ++k) {
						if (expected_borders[i][2 + k] != actual_borders[i]->surface_indexes[k]) {
							std::ostringstream oss;
							oss << "Failed boundary surface index with index " << i << std::endl;
							oss << "Expected: ";
							for (size_t kk(0); kk < expected_borders[i].size() - 2; ++kk)
								oss << expected_borders[i][2 + kk] << " "; oss << std::endl;
							oss << "Actual: ";
							for (size_t kk(0); kk < actual_borders[i]->surface_indexes.size(); ++kk)
								oss << actual_borders[i]->surface_indexes[kk] << " "; oss << std::endl;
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

	TEST_CLASS(CurvedCartesianMeshLibTest) {
	private:
		double_t accuracy = 1e-8;
		std::shared_ptr<IMeshBuffer> mesh_buffer;
		std::shared_ptr<IMeshGenerator> mesh_generator;
		std::shared_ptr<IMesh> mesh;
	public:
		
		TEST_METHOD(MathMesh)
		{
			size_t additional_x = 5;
			size_t additional_y = 5;
			size_t additional_z = 3;

			std::vector<std::array<double_t, 3>> points{
				{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {2.0, 0.0, 0.0}, {3.0, 0.0, 0.0}, {4.0, 0.0, 0.0},
				{0.0, 1.0, 0.0}, {1.0, 1.0, 0.0}, {2.0, 1.0, 0.0}, {3.0, 1.0, 0.0}, {4.0, 1.0, 0.0},
				{0.0, 2.0, 0.0}, {1.0, 2.0, 0.0}, {2.0, 2.0, 0.0}, {3.0, 2.0, 0.0}, {4.0, 2.0, 0.0},
				{0.0, 3.0, 0.0}, {1.0, 3.0, 0.0}, {2.0, 3.0, 0.0}, {3.0, 3.0, 0.0}, {4.0, 3.0, 0.0},
				{0.0, 4.0, 0.0}, {1.0, 4.0, 0.0}, {2.0, 4.0, 0.0}, {3.0, 4.0, 0.0}, {4.0, 4.0, 0.0},

				{0.0, 0.0, 1.0}, {1.0, 0.0, 1.0}, {2.0, 0.0, 1.0}, {3.0, 0.0, 1.0}, {4.0, 0.0, 1.0},
				{0.0, 1.0, 1.0}, {1.0, 1.0, 1.0}, {2.0, 1.0, 1.0}, {3.0, 1.0, 1.0}, {4.0, 1.0, 1.0},
				{0.0, 2.0, 1.0}, {1.0, 2.0, 1.0}, {2.0, 2.0, 1.0}, {3.0, 2.0, 1.0}, {4.0, 2.0, 1.0},
				{0.0, 3.0, 1.0}, {1.0, 3.0, 1.0}, {2.0, 3.0, 1.0}, {3.0, 3.0, 1.0}, {4.0, 3.0, 1.0},
				{0.0, 4.0, 1.0}, {1.0, 4.0, 1.0}, {2.0, 4.0, 1.0}, {3.0, 4.0, 1.0}, {4.0, 4.0, 1.0},

				{0.0, 0.0, 2.0},   {1.0, 0.0, 2.125}, {2.0, 0.0, 2.5},   {3.0, 0.0, 3.125}, {4.0, 0.0, 4.0},
				{0.0, 1.0, 2.125}, {1.0, 1.0, 2.25},  {2.0, 1.0, 2.625}, {3.0, 1.0, 3.25},  {4.0, 1.0, 4.125},
				{0.0, 2.0, 2.5},   {1.0, 2.0, 2.625}, {2.0, 2.0, 3.0}, {3.0, 2.0, 3.625}, {4.0, 2.0, 4.5},
				{0.0, 3.0, 3.125}, {1.0, 3.0, 3.25}, {2.0, 3.0, 3.625}, {3.0, 3.0, 4.25}, {4.0, 3.0, 5.125},
				{0.0, 4.0, 4.0},   {1.0, 4.0, 4.125}, {2.0, 4.0, 4.5}, {3.0, 4.0, 5.125}, {4.0, 4.0, 6.0},
			};
			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 4, 0, 4, 0, 2}, {1.0, 1.0, 1.0}}
			};
			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{1, 1.0},
				{2, 1.0},
			};
			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 4, 0, 4, 0, 0},
				{1, 1, 0, 4, 0, 4, 2, 2},
				{1, 1, 0, 4, 0, 0, 0, 2},
				{1, 1, 0, 4, 4, 4, 0, 2},
				{1, 1, 0, 0, 0, 4, 0, 2},
				{1, 1, 4, 4, 0, 4, 0, 2},
			};
			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();
		}

		TEST_METHOD(DrawingCubic) {
			size_t additional_x = 3;
			size_t additional_y = 3;
			size_t additional_z = 3;

			std::vector<std::array<double_t, 3>> points{
				{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {2.0, 0.0, 0.0},
				{0.0, 1.0, 0.0}, {1.0, 1.0, 0.0}, {2.0, 1.0, 0.0},
				{0.0, 2.0, 0.0}, {1.0, 2.0, 0.0}, {2.0, 2.0, 0.0},

				{0.0, 0.0, 1.0}, {1.0, 0.0, 1.0}, {2.0, 0.0, 1.0},
				{0.0, 1.0, 1.0}, {1.0, 1.0, 1.0}, {2.0, 1.0, 1.0},
				{0.0, 2.0, 1.0}, {1.0, 2.0, 1.0}, {2.0, 2.0, 1.0},

				{0.0, 0.0, 2.0}, {1.0, 0.0, 2.0}, {2.0, 0.0, 2.0},
				{0.0, 1.0, 2.0}, {1.0, 1.0, 2.0}, {2.0, 1.0, 2.0},
				{0.0, 2.0, 2.0}, {1.0, 2.0, 2.0}, {2.0, 2.0, 2.0},

			};

			//std::vector<std::array<double_t, 3>> points{
			//	{4.0, -1.0, 0.0}, {4.0, 0.0, 0.0}, {3.4641, 2.0, 0.0}, {2.0, 3.4641, 0.0}, {0.0, 4.0, 0.0}, {-1.0, 4.0, 0.0},
			//	{6.0, -1.0, 0.0}, {6.0, 0.0, 0.0}, {5.1962, 3.0, 0.0}, {3.0, 5.1962, 0.0}, {0.0, 6.0, 0.0}, {-1.0, 6.0, 0.0},
			//	
			//	{4.0, -1.0, 1.0}, {4.0, 0.0, 1.0}, {3.4641, 2.0, 1.0}, {2.0, 3.4641, 1.0}, {0.0, 4.0, 1.0}, {-1.0, 4.0, 1.0},
			//	{6.0, -1.0, 1.0}, {6.0, 0.0, 1.0}, {5.1962, 3.0, 1.0}, {3.0, 5.1962, 1.0}, {0.0, 6.0, 1.0}, {-1.0, 6.0, 1.0},
			//	
			//};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 2, 0, 2, 0, 2}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{1, 1.0},
				{1, 1.0},
			};

			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 2, 0, 2, 0, 0},
				{1, 1, 0, 2, 0, 2, 2, 2},
				{1, 1, 0, 2, 0, 0, 0, 2},
				{1, 1, 0, 2, 2, 2, 0, 2},
				{1, 1, 0, 0, 0, 2, 0, 2},
				{1, 1, 2, 2, 0, 2, 0, 2},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();

		}

		TEST_METHOD(DrawingPlateAboveX) {
			size_t additional_x = 4;
			size_t additional_y = 2;
			size_t additional_z = 2;

			std::vector<std::array<double_t, 3>> points{
				{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0}, {2.0, 0.0, 0.0}, {3.0, 0.0, 0.0},
				{0.0, 1.0, 0.0}, {1.0, 1.0, 0.0}, {2.0, 1.0, 0.0}, {3.0, 1.0, 0.0},

				{0.0, 0.0, 1.0}, {1.0, 0.0, 1.0}, {2.0, 0.0, 1.0}, {3.0, 0.0, 1.0},
				{0.0, 1.0, 1.0}, {1.0, 1.0, 1.0}, {2.0, 1.0, 1.0}, {3.0, 1.0, 1.0},
				
			};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 3, 0, 1, 0, 1}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{2, 1.0},
				{2, 1.0},
				{2, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{1, 1.0},
			};

			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 3, 0, 1, 0, 0},
				{1, 1, 0, 3, 0, 1, 1, 1},
				{1, 1, 0, 3, 0, 0, 0, 1},
				{1, 1, 0, 3, 1, 1, 0, 1},
				{1, 1, 0, 0, 0, 1, 0, 1},
				{1, 1, 3, 3, 0, 1, 0, 1},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();

		}

		TEST_METHOD(DrawingPlateAboveY) {
			size_t additional_x = 2;
			size_t additional_y = 4;
			size_t additional_z = 2;

			std::vector<std::array<double_t, 3>> points{
				{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0},
				{0.0, 1.0, 0.0}, {1.0, 1.0, 0.0},
				{0.0, 2.0, 0.0}, {1.0, 2.0, 0.0},
				{0.0, 3.0, 0.0}, {1.0, 3.0, 0.0},

				{0.0, 0.0, 1.0}, {1.0, 0.0, 1.0},
				{0.0, 1.0, 1.0}, {1.0, 1.0, 1.0},
				{0.0, 2.0, 1.0}, {1.0, 2.0, 1.0},
				{0.0, 3.0, 1.0}, {1.0, 3.0, 1.0},
			};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 1, 0, 3, 0, 1}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{2, 1.0},
				{2, 1.0},
				{2, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{1, 1.0},
			};

			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 1, 0, 3, 0, 0},
				{1, 1, 0, 1, 0, 3, 1, 1},
				{1, 1, 0, 1, 0, 0, 0, 1},
				{1, 1, 0, 1, 3, 3, 0, 1},
				{1, 1, 0, 0, 0, 3, 0, 1},
				{1, 1, 1, 1, 0, 3, 0, 1},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();


		}

		TEST_METHOD(DrawingPlateAboveZ) {
			size_t additional_x = 2;
			size_t additional_y = 2;
			size_t additional_z = 4;

			std::vector<std::array<double_t, 3>> points{
				{0.0, 0.0, 0.0}, {1.0, 0.0, 0.0},
				{0.0, 1.0, 0.0}, {1.0, 1.0, 0.0},
			
				{0.0, 0.0, 1.0}, {1.0, 0.0, 1.0},
				{0.0, 1.0, 1.0}, {1.0, 1.0, 1.0},
			
				{0.0, 0.0, 2.0}, {1.0, 0.0, 2.0},
				{0.0, 1.0, 2.0}, {1.0, 1.0, 2.0},
			
				{0.0, 0.0, 3.0}, {1.0, 0.0, 3.0},
				{0.0, 1.0, 3.0}, {1.0, 1.0, 3.0},			
			};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 1, 0, 1, 0, 3}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{2, 1.0},
				{2, 1.0},
				{2, 1.0}, 
			};

			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 1, 0, 1, 0, 0},
				{1, 1, 0, 1, 0, 1, 3, 3},
				{1, 1, 0, 1, 0, 0, 0, 3},
				{1, 1, 0, 1, 1, 1, 0, 3},
				{1, 1, 0, 0, 0, 1, 0, 3},
				{1, 1, 1, 1, 0, 1, 0, 3},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();


		}

		TEST_METHOD(DrawingVenturiTube) {
			size_t additional_x = 3;
			size_t additional_y = 8;
			size_t additional_z = 3;

			std::vector<std::array<double_t, 3>> points{
				{-2.12132, 0.0, -2.12132}, {0.0, 0.0, -3.0}, {2.12132, 0.0, -2.12132},
				{-2.12132, 1.0, -2.12132}, {0.0, 1.0, -3.0}, {2.12132, 1.0, -2.12132},
				{-2.12132, 5.0, -2.12132}, {0.0, 5.0, -3.0}, {2.12132, 5.0, -2.12132},
				{-0.70711, 9.0, -0.70711}, {0.0, 9.0, -1.0}, {0.70711, 9.0, -0.70711},
				{-0.70711, 11.0, -0.70711}, {0.0, 11.0, -1.0}, {0.70711, 11.0, -0.70711},
				{-2.12132, 15.0, -2.12132}, {0.0, 15.0, -3.0}, {2.12132, 15.0, -2.12132},
				{-2.12132, 19.0, -2.12132}, {0.0, 19.0, -3.0}, {2.12132, 19.0, -2.12132},
				{-2.12132, 20.0, -2.12132}, {0.0, 20.0, -3.0}, {2.12132, 20.0, -2.12132},

				{-3.0,  0.0, 0.0}, {0.0,  0.0, 0.0}, {3.0,  0.0, 0.0},
				{-3.0,  1.0, 0.0}, {0.0,  1.0, 0.0}, {3.0,  1.0, 0.0},
				{-3.0,  5.0, 0.0}, {0.0,  5.0, 0.0}, {3.0,  5.0, 0.0},
				{-1.0,  9.0, 0.0}, {0.0,  9.0, 0.0}, {1.0,  9.0, 0.0},
				{-1.0, 11.0, 0.0}, {0.0, 11.0, 0.0}, {1.0, 11.0, 0.0},
				{-3.0, 15.0, 0.0}, {0.0, 15.0, 0.0}, {3.0, 15.0, 0.0},
				{-3.0, 19.0, 0.0}, {0.0, 19.0, 0.0}, {3.0, 19.0, 0.0},
				{-3.0, 20.0, 0.0}, {0.0, 20.0, 0.0}, {3.0, 20.0, 0.0},

				{-2.12132, 0.0, 2.12132}, {0.0, 0.0, 3.0}, {2.12132, 0.0, 2.12132},
				{-2.12132, 1.0, 2.12132}, {0.0, 1.0, 3.0}, {2.12132, 1.0, 2.12132},
				{-2.12132, 5.0, 2.12132}, {0.0, 5.0, 3.0}, {2.12132, 5.0, 2.12132},
				{-0.70711, 9.0, 0.70711}, {0.0, 9.0, 1.0}, {0.70711, 9.0, 0.70711},
				{-0.70711, 11.0, 0.70711}, {0.0, 11.0, 1.0}, {0.70711, 11.0, 0.70711},
				{-2.12132, 15.0, 2.12132}, {0.0, 15.0, 3.0}, {2.12132, 15.0, 2.12132},
				{-2.12132, 19.0, 2.12132}, {0.0, 19.0, 3.0}, {2.12132, 19.0, 2.12132},
				{-2.12132, 20.0, 2.12132}, {0.0, 20.0, 3.0}, {2.12132, 20.0, 2.12132},
			};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 2, 0, 5, 0, 2}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{1, 1.0},
				{2, 1.0},
				{2, 1.0},
				{1, 1.0},
				{2, 1.0},
				{2, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{1, 1.0},
				{1, 1.0},
			};

			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 2, 0, 7, 0, 0},
				{1, 1, 0, 2, 0, 7, 2, 2},
				{1, 1, 0, 2, 0, 0, 0, 2},
				{1, 1, 0, 2, 7, 7, 0, 2},
				{1, 1, 0, 0, 0, 7, 0, 2},
				{1, 1, 2, 2, 0, 7, 0, 2},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();

		}

		TEST_METHOD(TestCurvedSurface)
		{
			size_t additional_x = 5;
			size_t additional_y = 3;
			size_t additional_z = 3;
		

			std::vector<std::array<double_t, 3>> points{
				{-1.0, 0.0, -1.0}, {-0.5, 0.0, -1.0}, {0.0, 0.0, -1.0}, {0.5, 0.0, -1.0}, {1.0, 0.0, -1.0},
				{-1.0, 1.0, -1.0}, {-0.5, 1.0, -1.0}, {0.0, 1.0, -1.0}, {0.5, 1.0, -1.0}, {1.0, 1.0, -1.0},
				{-1.0, 2.0, -1.0}, {-0.5, 2.0, -1.0}, {0.0, 2.0, -1.0}, {0.5, 2.0, -1.0}, {1.0, 2.0, -1.0},

				{-1.0, 0.0, 0.0}, {-0.5, 0.0, 0.0}, {0.0, 0.0, 0.0}, {0.5, 0.0, 0.0}, {1.0, 0.0, 0.0},
				{-1.0, 1.0, 0.0}, {-0.5, 1.0, 0.0}, {0.0, 1.0, 0.0}, {0.5, 1.0, 0.0}, {1.0, 1.0, 0.0},
				{-1.0, 2.0, 0.0}, {-0.5, 2.0, 0.0}, {0.0, 2.0, 0.0}, {0.5, 2.0, 0.0}, {1.0, 2.0, 0.0},

				{-1.0, 0.0, 1.0}, {-0.7071, 0.0, 1.7071}, {0.0, 0.0, 2.0}, {0.7071, 0.0, 1.7071}, {1.0, 0.0, 1.0},
				{-1.0, 1.0, 1.0}, {-0.7071, 1.0, 1.7071}, {0.0, 1.0, 2.0}, {0.7071, 1.0, 1.7071}, {1.0, 1.0, 1.0},
				{-1.0, 2.0, 1.0}, {-0.7071, 2.0, 1.7071}, {0.0, 2.0, 2.0}, {0.7071, 2.0, 1.7071}, {1.0, 2.0, 1.0},
			};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 4, 0, 2, 0, 2}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{2, 1.0},
				{3, 1.0},
				{3, 1.0},
				{2, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{1, 1.0},
				{2, 1.0},
			};
			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 4, 0, 2, 0, 0},
				{1, 1, 0, 4, 0, 2, 2, 2},
				{1, 1, 0, 4, 0, 0, 0, 2},
				{1, 1, 0, 4, 2, 2, 0, 2},
				{1, 1, 0, 0, 0, 2, 0, 2},
				{1, 1, 4, 4, 0, 2, 0, 2},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();

		}

		TEST_METHOD(DrawingCurvedPlate) {
			size_t additional_x = 6;
			size_t additional_y = 2;
			size_t additional_z = 2;

			std::vector<std::array<double_t, 3>> points{
				{-1.0, 4.0, 0.0}, {0.0, 4.0, 0.0}, {2.0, 3.4641, 0.0}, {3.4641, 2.0, 0.0}, {4.0, 0.0, 0.0}, {4.0, -1.0, 0.0},
				{-1.0, 6.0, 0.0}, {0.0, 6.0, 0.0}, {3.0, 5.1962, 0.0}, {5.1962, 3.0, 0.0}, {6.0, 0.0, 0.0}, {6.0, -1.0, 0.0},
				
				{-1.0, 4.0, 1.0}, {0.0, 4.0, 1.0}, {2.0, 3.4641, 1.0}, {3.4641, 2.0, 1.0}, {4.0, 0.0, 1.0}, {4.0, -1.0, 1.0},
				{-1.0, 6.0, 1.0}, {0.0, 6.0, 1.0}, {3.0, 5.1962, 1.0}, {5.1962, 3.0, 1.0}, {6.0, 0.0, 1.0}, {6.0, -1.0, 1.0},
			};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 5, 0, 1, 0, 1}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{1, 1.0},
				{3, 1.0},
				{3, 1.0},
				{3, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{2, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{2, 1.0},
			};

			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 5, 0, 1, 0, 0},
				{1, 1, 0, 5, 0, 1, 1, 1},
				{1, 1, 0, 5, 0, 0, 0, 1},
				{1, 1, 0, 5, 1, 1, 0, 1},
				{1, 1, 0, 0, 0, 1, 0, 1},
				{1, 1, 5, 5, 0, 1, 0, 1},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();

		}

		TEST_METHOD(DrawingVase) {
			size_t additional_x = 5;
			size_t additional_y = 5;
			size_t additional_z = 8;

			std::vector<std::array<double_t, 3>> points{
				{-1.41421, -1.41421, 0.0}, {-0.3473,  -1.96962, 0.0}, {0.0, -2.0, 0.0}, {0.3473,  -1.96962, 0.0}, {1.41421, -1.41421, 0.0},
				{-1.96962, -0.3473,  0.0}, {-0.70711, -0.70711, 0.0}, {0.0, -1.0, 0.0}, {0.70711, -0.70711, 0.0}, {1.96962, -0.3473,  0.0},
				{-2.0,      0.0,     0.0}, {-1.0,      0.0,     0.0}, {0.0,  0.0, 0.0}, {1.0,      0.0,     0.0}, {2.0,      0.0,     0.0},
				{-1.96962,  0.3473,  0.0}, {-0.70711,  0.70711, 0.0}, {0.0,  1.0, 0.0}, {0.70711,  0.70711, 0.0}, {1.96962,  0.3473,  0.0},
				{-1.41421,  1.41421, 0.0}, {-0.3473,   1.96962, 0.0}, {0.0,  2.0, 0.0}, {0.3473,   1.96962, 0.0}, {1.41421,  1.41421, 0.0},

				{-1.41421, -1.41421, 0.5}, {-0.3473,  -1.96962, 0.5}, {0.0, -2.0, 0.5}, {0.3473,  -1.96962, 0.5}, {1.41421, -1.41421, 0.5},
				{-1.96962, -0.3473,  0.5}, {-0.70711, -0.70711, 0.5}, {0.0, -1.0, 0.5}, {0.70711, -0.70711, 0.5}, {1.96962, -0.3473,  0.5},
				{-2.0,      0.0,     0.5}, {-1.0,      0.0,     0.5}, {0.0,  0.0, 0.5}, {1.0,      0.0,     0.5}, {2.0,      0.0,     0.5},
				{-1.96962,  0.3473,  0.5}, {-0.70711,  0.70711, 0.5}, {0.0,  1.0, 0.5}, {0.70711,  0.70711, 0.5}, {1.96962,  0.3473,  0.5},
				{-1.41421,  1.41421, 0.5}, {-0.3473,   1.96962, 0.5}, {0.0,  2.0, 0.5}, {0.3473,   1.96962, 0.5}, {1.41421,  1.41421, 0.5},

				{-2.12132, -2.12132, 1.0}, {-0.52094, -2.95442, 1.0}, {0.0, -3.0, 1.0}, {0.52094, -2.95442, 1.0}, {2.12132, -2.12132, 1.0},
				{-2.95442, -0.52094, 1.0}, {-1.06066, -1.06066, 1.0}, {0.0, -1.5, 1.0}, {1.06066, -1.06066, 1.0}, {2.95442, -0.52094, 1.0},
				{-3.0,      0.0,     1.0}, {-1.5,      0.0,     1.0}, {0.0,  0.0, 1.0}, {1.5,      0.0,     1.0}, {3.0,      0.0,     1.0},
				{-2.95442,  0.52094, 1.0}, {-1.06066,  1.06066, 1.0}, {0.0,  1.5, 1.0}, {1.06066,  1.06066, 1.0}, {2.95442,  0.52094, 1.0},
				{-2.12132,  2.12132, 1.0}, {-0.52094,  2.95442, 1.0}, {0.0,  3.0, 1.0}, {0.52094,  2.95442, 1.0}, {2.12132,  2.12132, 1.0},

				{-2.82842, -2.82842, 3.0}, {-0.6946,  -3.93924, 3.0}, {0.0, -4.0, 3.0}, {0.6946,  -3.93924, 3.0}, {2.82842, -2.82842, 3.0},
				{-3.93924, -0.6946,  3.0}, {-1.06066, -1.06066, 3.0}, {0.0, -2.0, 3.0}, {1.06066, -1.06066, 3.0}, {3.93924, -0.6946,  3.0},
				{-4.0,      0.0,     3.0}, {-2.0,      0.0,     3.0}, {0.0,  0.0, 3.0}, {2.0,      0.0,     3.0}, {4.0,      0.0,     3.0},
				{-3.93924,  0.6946,  3.0}, {-1.06066,  1.06066, 3.0}, {0.0,  2.0, 3.0}, {1.06066,  1.06066, 3.0}, {3.93924,  0.6946,  3.0},
				{-2.82842,  2.82842, 3.0}, {-0.6946,   3.93924, 3.0}, {0.0,  4.0, 3.0}, {0.6946,   3.93924, 3.0}, {2.82842,  2.82842, 3.0},

				{-1.41421, -1.41421, 5.0}, {-0.3473,  -1.96962, 5.0}, {0.0, -2.0, 5.0}, {0.3473,  -1.96962, 5.0}, {1.41421, -1.41421, 5.0},
				{-1.96962, -0.3473,  5.0}, {-0.70711, -0.70711, 5.0}, {0.0, -1.0, 5.0}, {0.70711, -0.70711, 5.0}, {1.96962, -0.3473,  5.0},
				{-2.0,      0.0,     5.0}, {-1.0,      0.0,     5.0}, {0.0,  0.0, 5.0}, {1.0,      0.0,     5.0}, {2.0,      0.0,     5.0},
				{-1.96962,  0.3473,  5.0}, {-0.70711,  0.70711, 5.0}, {0.0,  1.0, 5.0}, {0.70711,  0.70711, 5.0}, {1.96962,  0.3473,  5.0},
				{-1.41421,  1.41421, 5.0}, {-0.3473,   1.96962, 5.0}, {0.0,  2.0, 5.0}, {0.3473,   1.96962, 5.0}, {1.41421,  1.41421, 5.0},

				{-1.41421, -1.41421, 5.5}, {-0.3473,  -1.96962, 5.5}, {0.0, -2.0, 5.5}, {0.3473,  -1.96962, 5.5}, {1.41421, -1.41421, 5.5},
				{-1.96962, -0.3473,  5.5}, {-0.70711, -0.70711, 5.5}, {0.0, -1.0, 5.5}, {0.70711, -0.70711, 5.5}, {1.96962, -0.3473,  5.5},
				{-2.0,      0.0,     5.5}, {-1.0,      0.0,     5.5}, {0.0,  0.0, 5.5}, {1.0,      0.0,     5.5}, {2.0,      0.0,     5.5},
				{-1.96962,  0.3473,  5.5}, {-0.70711,  0.70711, 5.5}, {0.0,  1.0, 5.5}, {0.70711,  0.70711, 5.5}, {1.96962,  0.3473,  5.5},
				{-1.41421,  1.41421, 5.5}, {-0.3473,   1.96962, 5.5}, {0.0,  2.0, 5.5}, {0.3473,   1.96962, 5.5}, {1.41421,  1.41421, 5.5},

				{-2.82842, -2.82842, 7.0}, {-0.6946,  -3.93924, 7.0}, {0.0, -4.0, 7.0}, {0.6946,  -3.93924, 7.0}, {2.82842, -2.82842, 7.0},
				{-3.93924, -0.6946,  7.0}, {-1.06066, -1.06066, 7.0}, {0.0, -2.0, 7.0}, {1.06066, -1.06066, 7.0}, {3.93924, -0.6946,  7.0},
				{-4.0,      0.0,     7.0}, {-2.0,      0.0,     7.0}, {0.0,  0.0, 7.0}, {2.0,      0.0,     7.0}, {4.0,      0.0,     7.0},
				{-3.93924,  0.6946,  7.0}, {-1.06066,  1.06066, 7.0}, {0.0,  2.0, 7.0}, {1.06066,  1.06066, 7.0}, {3.93924,  0.6946,  7.0},
				{-2.82842,  2.82842, 7.0}, {-0.6946,   3.93924, 7.0}, {0.0,  4.0, 7.0}, {0.6946,   3.93924, 7.0}, {2.82842,  2.82842, 7.0},
				
				{-2.82842, -2.82842, 7.5}, {-0.6946,  -3.93924, 7.5}, {0.0, -4.0, 7.5}, {0.6946,  -3.93924, 7.5}, {2.82842, -2.82842, 7.5},
				{-3.93924, -0.6946,  7.5}, {-1.06066, -1.06066, 7.5}, {0.0, -2.0, 7.5}, {1.06066, -1.06066, 7.5}, {3.93924, -0.6946,  7.5},
				{-4.0,      0.0,     7.5}, {-2.0,      0.0,     7.5}, {0.0,  0.0, 7.5}, {2.0,      0.0,     7.5}, {4.0,      0.0,     7.5},
				{-3.93924,  0.6946,  7.5}, {-1.06066,  1.06066, 7.5}, {0.0,  2.0, 7.5}, {1.06066,  1.06066, 7.5}, {3.93924,  0.6946,  7.5},
				{-2.82842,  2.82842, 7.5}, {-0.6946,   3.93924, 7.5}, {0.0,  4.0, 7.5}, {0.6946,   3.93924, 7.5}, {2.82842,  2.82842, 7.5},
			};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 4, 0, 4, 0, 7}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{1, 1.0},
				{1, 1.0},
				{2, 1.0},
				{2, 1.0},
				{1, 1.0},
				{2, 1.0},
				{1, 1.0},
			};

			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 4, 0, 4, 0, 0},
				{1, 1, 0, 4, 0, 4, 7, 7},
				{1, 1, 0, 4, 0, 0, 0, 7},
				{1, 1, 0, 4, 4, 4, 0, 7},
				{1, 1, 0, 0, 0, 4, 0, 7},
				{1, 1, 4, 4, 0, 4, 0, 7},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();


		}

		TEST_METHOD(DrawingSimpleExampleAnomaly) {
			size_t additional_x = 5;
			size_t additional_y = 5;
			size_t additional_z = 5;

			std::vector<std::array<double_t, 3>> points{
				{-10.0, -10.0, -10.0}, {-5.0, -10.0, -10.0}, {0.0, -10.0, -10.0}, {5.0, -10.0, -10.0}, {10.0, -10.0, -10.0},
				{-10.0,  -5.0, -10.0}, {-5.0,  -5.0, -10.0}, {0.0,  -5.0, -10.0}, {5.0,  -5.0, -10.0}, {10.0,  -5.0, -10.0},
				{-10.0,   0.0, -10.0}, {-5.0,   0.0, -10.0}, {0.0,   0.0, -10.0}, {5.0,   0.0, -10.0}, {10.0,   0.0, -10.0},
				{-10.0,   5.0, -10.0}, {-5.0,   5.0, -10.0}, {0.0,   5.0, -10.0}, {5.0,   5.0, -10.0}, {10.0,   5.0, -10.0},
				{-10.0,  10.0, -10.0}, {-5.0,  10.0, -10.0}, {0.0,  10.0, -10.0}, {5.0,  10.0, -10.0}, {10.0,  10.0, -10.0},
			
				{-10.0, -10.0,  -5.0}, {-5.0, -10.0,  -5.0}, {0.0, -10.0,  -5.0}, {5.0, -10.0,  -5.0}, {10.0, -10.0,  -5.0},
				{-10.0,  -5.0,  -5.0}, {-5.0,  -5.0,  -5.0}, {0.0,  -5.0,  -5.0}, {5.0,  -5.0,  -5.0}, {10.0,  -5.0,  -5.0},
				{-10.0,   0.0,  -5.0}, {-5.0,   0.0,  -5.0}, {0.0,   0.0,  -5.0}, {5.0,   0.0,  -5.0}, {10.0,   0.0,  -5.0},
				{-10.0,   5.0,  -5.0}, {-5.0,   5.0,  -5.0}, {0.0,   5.0,  -5.0}, {5.0,   5.0,  -5.0}, {10.0,   5.0,  -5.0},
				{-10.0,  10.0,  -5.0}, {-5.0,  10.0,  -5.0}, {0.0,  10.0,  -5.0}, {5.0,  10.0,  -5.0}, {10.0,  10.0,  -5.0},
			
				{-10.0, -10.0,   0.0}, {-2.5, -10.0,   0.0}, {0.0, -10.0,   0.0}, {2.5, -10.0,   0.0}, {10.0, -10.0,   0.0},
				{-10.0,  -2.5,   0.0}, {-2.5,  -2.5,   0.0}, {0.0,  -2.5,   0.0}, {2.5,  -2.5,   0.0}, {10.0,  -2.5,   0.0},
				{-10.0,   0.0,   0.0}, {-2.5,   0.0,   0.0}, {0.0,   0.0,   0.0}, {2.5,   0.0,   0.0}, {10.0,   0.0,   0.0},
				{-10.0,   2.5,   0.0}, {-2.5,   2.5,   0.0}, {0.0,   2.5,   0.0}, {2.5,   2.5,   0.0}, {10.0,   2.5,   0.0},
				{-10.0,  10.0,   0.0}, {-2.5,  10.0,   0.0}, {0.0,  10.0,   0.0}, {2.5,  10.0,   0.0}, {10.0,  10.0,   0.0},
			
				{-10.0, -10.0,  1.25}, {-5.0, -10.0,  1.25}, {0.0, -10.0,  1.25}, {5.0, -10.0,  1.25}, {10.0, -10.0,  1.25},
				{-10.0,  -5.0,  1.25}, {-5.0,  -5.0,  1.25}, {0.0,  -5.0,  1.25}, {5.0,  -5.0,  1.25}, {10.0,  -5.0,  1.25},
				{-10.0,   0.0,  1.25}, {-5.0,   0.0,  1.25}, {0.0,   0.0,  1.25}, {5.0,   0.0,  1.25}, {10.0,   0.0,  1.25},
				{-10.0,   5.0,  1.25}, {-5.0,   5.0,  1.25}, {0.0,   5.0,  1.25}, {5.0,   5.0,  1.25}, {10.0,   5.0,  1.25},
				{-10.0,  10.0,  1.25}, {-5.0,  10.0,  1.25}, {0.0,  10.0,  1.25}, {5.0,  10.0,  1.25}, {10.0,  10.0,  1.25},

				{-10.0, -10.0,  10.0}, {-5.0, -10.0,  10.0}, {0.0, -10.0,  10.0}, {5.0, -10.0,  10.0}, {10.0, -10.0,  10.0},
				{-10.0,  -5.0,  10.0}, {-5.0,  -5.0,  10.0}, {0.0,  -5.0,  10.0}, {5.0,  -5.0,  10.0}, {10.0,  -5.0,  10.0},
				{-10.0,   0.0,  10.0}, {-5.0,   0.0,  10.0}, {0.0,   0.0,  10.0}, {5.0,   0.0,  10.0}, {10.0,   0.0,  10.0},
				{-10.0,   5.0,  10.0}, {-5.0,   5.0,  10.0}, {0.0,   5.0,  10.0}, {5.0,   5.0,  10.0}, {10.0,   5.0,  10.0},
				{-10.0,  10.0,  10.0}, {-5.0,  10.0,  10.0}, {0.0,  10.0,  10.0}, {5.0,  10.0,  10.0}, {10.0,  10.0,  10.0},
			};

			size_t areas_amount(1);
			std::vector<field3D> areas{
				{{0, 4, 0, 4, 0, 4}, {1.0, 1.0, 1.0}}
			};

			std::vector<std::pair<size_t, double_t>> points_x_delimeters{
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_y_delimeters{
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
			};
			std::vector<std::pair<size_t, double_t>> points_z_delimeters{
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
				{1, 1.0},
			};
			
			size_t borders_amount(6);
			std::vector<std::array<size_t, 8>> borders_indexes{
				{1, 1, 0, 4, 0, 4, 0, 0},
				{1, 1, 0, 4, 0, 4, 4, 4},
				{1, 1, 0, 4, 0, 0, 0, 4},
				{1, 1, 0, 4, 4, 4, 0, 4},
				{1, 1, 0, 0, 0, 4, 0, 4},
				{1, 1, 4, 4, 0, 4, 0, 4},
			};

			mesh_buffer = std::make_shared<CurvedCartesian3DBuffer>(additional_x, additional_y, additional_z,
				points,
				areas_amount, areas,
				points_x_delimeters, points_y_delimeters, points_z_delimeters,
				borders_amount, borders_indexes);
			decltype(auto) buf = *std::dynamic_pointer_cast<CurvedCartesian3DBuffer>(mesh_buffer).get();
			//mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator<Parallelepiped>>(buf);
			mesh_generator = std::make_shared<CurvedCartesian3DMeshGenerator>(buf);
			mesh = mesh_generator->generate();
			IO::write_mesh(mesh);
			//decltype(auto) m_writer = MeshWriter::create(mesh);
			//m_writer->write();


		}

		BEGIN_TEST_METHOD_ATTRIBUTE(TestPoints)
			TEST_IGNORE()
		END_TEST_METHOD_ATTRIBUTE()
		TEST_METHOD(TestPoints) {
			Assert::Fail();
		}
	};
}