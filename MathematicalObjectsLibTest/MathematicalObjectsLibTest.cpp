#include <MathematicalObjects.h>
#include <iomanip>
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MathematicalObjectsLibTest {
	TEST_CLASS(VectorTest)
	{
	private:
		int size;
		double* x;
		double_t accuracy;
		Vector v_copy;
	public:
		
		TEST_METHOD_INITIALIZE(ComponentsInitialize)
		{
			size = 4;
			x = new double[size] {1, 3, 5, 6};
			accuracy = 1E-14;
		}

		TEST_METHOD_CLEANUP(ComponentsCleanup)
		{
			delete x;
		}

		TEST_METHOD(TestEmptyConstructor)
		{
			Vector v_empty;
			decltype(v_empty.get_size()) result = v_empty.get_size();
			decltype(v_empty.get_size()) expected = 0;
			Assert::AreEqual(expected, result);
		}

		TEST_METHOD(TestConstructor)
		{
			Vector v(size);
			decltype(v.get_size()) result = v.get_size();
			decltype(v.get_size()) expected = size;
			Assert::AreEqual(expected, result);
		}

		TEST_METHOD(TestConstructorForPardiso)
		{
			Vector v(x, size);
			decltype(v.get_size()) result = v.get_size();
			decltype(v.get_size()) expected = size;
			Assert::AreEqual(expected, result);
		}

		TEST_METHOD(TestVectorGetter)
		{
			Vector v(x, size);
			for (size_t i(0); i < size; ++i) if (v(i) != x[i]) Assert::Fail();
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestVectorGetterOutOfRangePointer)
		{
			Vector* v = new Vector(x, size);
			Assert::ExpectException<std::exception>([v]() { v->get_at(5); });
			delete v;
		}
		
		TEST_METHOD(TestVectorGetterOutOfRange)
		{
			Vector v(x, size);
			Assert::ExpectException<std::exception>([v]() { v(5); });
		}

		TEST_METHOD(TestVectorSetter)
		{
			double* x_updated = new double[size] {-1, 4, 5, 7};
			Vector v(x, size);
			v.set_at(0, -1);
			v(1) = 4;
			v.set_at(3, 7);
			for (size_t i(0); i < size; ++i) if (v(i) != x_updated[i]) Assert::Fail();
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestVectorNorma)
		{
			Vector v(x, size);
			decltype(auto) result = v.norma();
			decltype(auto) expected = 0.0;
			for (int i(0); i < size; ++i)
				expected += x[i] * x[i];
			expected = sqrt(expected);
			Assert::IsTrue(abs(expected - result) >= accuracy);
		}

		TEST_METHOD(TestVectorCopyPointer)
		{
			Vector v(x, size);
			v_copy.copy(&v);
			for (size_t i(0); i < size; ++i) if (v(i) != v_copy(i)) Assert::Fail();
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestVectorCopy)
		{
			Vector v(x, size);
			v_copy.copy(v);
			for (size_t i(0); i < size; ++i) if (v(i) != v_copy(i)) Assert::Fail();
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestVectorsAddition)
		{
			double* elems1 = new double[size] {4, 6, 2, 6};
			double* elems2 = new double[size] {2, 5, 2, 7};
			double* elems_result = new double[size] {6, 11, 4, 13};

			Vector v1(elems1, size);
			Vector v2(elems2, size);
			decltype(auto) result = v1 + v2;
			for (int i(0); i < size; ++i)
				if (abs(result(i) - elems_result[i]) >= accuracy) Assert::Fail();
			delete[] elems_result;
			delete[] elems1;
			delete[] elems2;
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestVectorSubstraction)
		{
			double* elems1 = new double[size] {4, 6, 2, 6};
			double* elems2 = new double[size] {2, 5, 2, 7};
			double* elems_result = new double[size] {2, 1, 0, -1};

			Vector v1(elems1, size);
			Vector v2(elems2, size);
			decltype(auto) result = v1 - v2;
			for (int i(0); i < size; ++i)
				if (abs(result(i) - elems_result[i]) >= accuracy) Assert::Fail();
			delete[] elems_result;
			delete[] elems1;
			delete[] elems2;
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestVectorMultiplication)
		{
			double* elems1 = new double[size] {4, 6, 2, 6};
			double* elems2 = new double[size] {2, 5, 2, 7};
			double_t elems_result = 84.0;

			Vector v1(elems1, size);
			Vector v2(elems2, size);
			decltype(auto) result = v1 * v2;
			if (abs(result - elems_result) >= accuracy) Assert::Fail();
			delete[] elems1;
			delete[] elems2;
			Assert::IsTrue(true);
		}
	};

	TEST_CLASS(SparseMatrixTest)
	{
		double_t accuracy;

		std::vector<size_t> ig;
		std::vector<size_t> jg;

		std::vector<double_t> di;
		std::vector<double_t> al;
		std::vector<double_t> au;
		
		std::vector<std::vector<double_t>> matrix_template =
		{    {10.0, 1e-1,  0.0, 1e-3, 1e-4,  0.0,  0.0,  0.0,  0.0},
			 {1e-1, 10.0, 1e-1, 1e-2, 1e-3, 1e-4,  0.0,  0.0,  0.0},
			 { 0.0, 1e-1, 10.0,  0.0, 1e-2, 1e-3,  0.0,  0.0,  0.0},
			 {1e-3, 1e-2,  0.0, 10.0, 1e-1,  0.0, 1e-3, 1e-4,  0.0},
			 {1e-4, 1e-3, 1e-2, 1e-1, 10.0, 1e-1, 1e-2, 1e-3, 1e-4},
			 { 0.0, 1e-4, 1e-3,  0.0, 1e-1, 10.0,  0.0, 1e-2, 1e-3},
			 { 0.0,  0.0,  0.0, 1e-3, 1e-2,  0.0, 10.0, 1e-1,  0.0},
			 { 0.0,  0.0,  0.0, 1e-4, 1e-3, 1e-2, 1e-1, 10.0, 1e-1},
			 { 0.0,  0.0,  0.0,  0.0, 1e-4, 1e-3,  0.0, 1e-1, 10.0},
		};
		std::vector<double_t> x = { 1.0, 2.0, 3.0, 8.0, 6.0, 1.0, 2.0, 4.0, 1.0 };
		std::vector<double_t> b = {10.2086,
								   20.4861,
								   30.261,
								   80.6234,
								   60.9562,
								   10.6442,
								   20.468,
								   40.3168,
								   10.4016};


	public:

		TEST_METHOD_INITIALIZE(ComponentsInitialize)
		{
			ig = { 0, 0, 1, 2, 4, 8, 11, 13, 17, 20 };
			jg = { 0,
				   1,
				   0, 1,
				   0, 1, 2, 3,
				   1, 2, 4,
				   3, 4,
				   3, 4, 5, 6,
				   4, 5, 7 };
			di = { 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0 };
			al = { 1e-1,
				   1e-1,
				   1e-3, 1e-2,
				   1e-4, 1e-3, 1e-2, 1e-1,
				   1e-4, 1e-3, 1e-1,
				   1e-3, 1e-2,
				   1e-4, 1e-3, 1e-2, 1e-1,
				   1e-4, 1e-3, 1e-1 };
			au = al;

			accuracy = 1e-13;
		}

		TEST_METHOD_CLEANUP(ComponentsCleanup)
		{
		}

		TEST_METHOD(TestCreateEmptyMatrix)
		{
			try
			{
				decltype(auto) M = SparseMatrix::create({}, {}, {}, {}, {});
				decltype(M.get_size()) expected = 0;
				Assert::AreEqual(M.get_size(), expected);
			}
			catch (const std::exception& ex)
			{
				Logger::WriteMessage(ex.what());
				Assert::Fail();
			}
		}

		TEST_METHOD(TestCreateMatrix)
		{
			decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);
			decltype(M.get_size()) expected = 9;
			Assert::AreEqual(M.get_size(), expected);
		}

		TEST_METHOD(TestMatrixPortraitGenerationScalarElements)
		{
			std::vector<std::vector<size_t>> elems = { {0, 1, 3, 4},
													   {1, 2, 4, 5},
													   {3, 4, 6, 7},
													   {4, 5, 7, 8} };
			SparseMatrix A;
			A.generate_portrait(elems, 9);
			for (size_t i(0); i < ig.size(); ++i) if (ig[i] != A.ig(i)) Assert::Fail();
			for (size_t i(0); i < jg.size(); ++i) if (jg[i] != A.jg(i)) Assert::Fail();
			SparseMatrix Test(al, au, di, ig, jg);
			Assert::AreEqual(A.check_portrait(), Test.check_portrait());
		}
		
		BEGIN_TEST_METHOD_ATTRIBUTE(TestMatrixPortraitGenerationVectorElements)
			TEST_IGNORE()
			END_TEST_METHOD_ATTRIBUTE()
		TEST_METHOD(TestMatrixPortraitGenerationVectorElements)
		{
			Assert::Fail();
			std::vector<std::vector<size_t>> elems = { {0, 1, 3, 4},
													   {1, 2, 4, 5},
													   {3, 4, 6, 7},
													   {4, 5, 7, 8} };
		}
		
		TEST_METHOD(TestMatrixCopyPortrait)
		{
			decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);
			SparseMatrix empty;
			empty.copy_portrait(M);
			for (size_t i(0); i < ig.size(); ++i) if (empty.ig(i) != M.ig(i)) Assert::Fail();
			for (size_t i(0); i < jg.size(); ++i) if (empty.jg(i) != M.jg(i)) Assert::Fail();
			Assert::AreEqual(M.check_portrait(), empty.check_portrait());
		}
		
		TEST_METHOD(TestMatrixCopy)
		{
			decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);
			SparseMatrix empty;
			empty.copy(M);
			for (size_t i(0); i < ig.size(); ++i) if (empty.ig(i) != M.ig(i)) Assert::Fail();
			for (size_t i(0); i < jg.size(); ++i) if (empty.jg(i) != M.jg(i)) Assert::Fail();
			
			for (size_t i(0); i < di.size(); ++i) if (empty.di(i) != M.di(i)) Assert::Fail();
			for (size_t i(0); i < al.size(); ++i) if (empty.al(i) != M.al(i)) Assert::Fail();
			for (size_t i(0); i < au.size(); ++i) if (empty.au(i) != M.au(i)) Assert::Fail();
			Assert::AreEqual(M.check_portrait(), empty.check_portrait());
		}

		TEST_METHOD(TestMatrixGetter)
		{
			decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);
			for (size_t i(0); i < 9; ++i)
				for (size_t j(0); j < 9; ++j) {
					if (M(i, j) != matrix_template[i][j])
					{
						std::string msg = std::to_string(i) + " " + std::to_string(j) + "\n";
						std::string msg1 = std::to_string(M(i, j)) + " " + std::to_string(matrix_template[i][j]);
						Logger::WriteMessage(msg.c_str());
						Logger::WriteMessage(msg1.c_str());
						Assert::Fail();
					}
				}
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestMatrixSetter)
		{
			try {
				decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);

				decltype(auto) matrix_template_copy = matrix_template;
				for (size_t i(0); i < matrix_template_copy.size(); ++i)
					for (size_t j(i); j < matrix_template_copy[i].size(); ++j)
						matrix_template_copy[i][j] *= 10.0;
				
				for (size_t i(0); i < M.get_size(); ++i)
					for (size_t j(i); j < M.get_size(); ++j)
						M.set_value(i, j, M(i, j) * 10.0);

				for (size_t i(0); i < 9; ++i)
					for (size_t j(0); j < 9; ++j) {
						if (abs(M(i, j) - matrix_template_copy[i][j]) >= accuracy * 10.0)
						{
							std::ostringstream oss;
							oss << "Matrix at " << i << " " << j << " has too large difference." << std::endl;
							oss << std::scientific << std::setprecision(9) << abs(M(i, j) - matrix_template_copy[i][j]) << std::endl;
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

		TEST_METHOD(TestMatrixAndVectorMultiplication)
		{
			decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);
			Vector v(x.size());
			for (size_t i(0); i < x.size(); ++i) v(i) = x[i];
			decltype(v) ans = M * v;
			for (size_t i(0); i < ans.get_size(); ++i)
				if (abs(ans(i) - b[i]) >= accuracy)
				{
					std::string msg = std::to_string(i) + "\n";
					std::string delt = std::to_string(abs(ans(i) - b[i]));
					Logger::WriteMessage(msg.c_str());
					Logger::WriteMessage(delt.c_str());
					Assert::Fail();
				}
			Assert::IsTrue(true);
		}
		
		TEST_METHOD(TestScalarAndMatrixMultiplication)
		{
			decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);
			double_t c = 2.0;
			decltype(auto) res = c * M;
			for (size_t i(0); i < 9; ++i)
				for (size_t j(0); j < 9; ++j)
					if (abs(c * M(i, j) - res(i, j)) >= accuracy) Assert::Fail();
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestMatrixAndMatrixAddition)
		{
			decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);
			double_t c = 3.0;
			decltype(auto) M1 = c * M;

			decltype(auto) res = M + M1;

			for (size_t i(0); i < 9; ++i)
				for (size_t j(0); j < 9; ++j)
					if (abs(res(i, j) - (M1(i, j) + M(i, j))) >= accuracy) Assert::Fail();
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestMatrixAndMatrixSubstraction)
		{
			decltype(auto) M = SparseMatrix::create(al, au, di, ig, jg);
			double_t c = 3.0;
			decltype(auto) M1 = c * M;
			decltype(auto) res = M - M1;
			for (size_t i(0); i < 9; ++i)
				for (size_t j(0); j < 9; ++j)
					if (abs(res(i, j) - (M(i, j) - M1(i, j))) >= accuracy) Assert::Fail();
			Assert::IsTrue(true);
		}
	};
	
	TEST_CLASS(DenseMatrixTest)
	{
	private:
		double_t accuracy;
		std::vector<std::vector<double_t>> matrix_template =
		{ 
			 {10.0, 1e-1,  0.0, 1e-3, 1e-4,  0.0,  0.0,  0.0,  0.0},
			 {1e-1, 10.0, 1e-1, 1e-2, 1e-3, 1e-4,  0.0,  0.0,  0.0},
			 { 0.0, 1e-1, 10.0,  0.0, 1e-2, 1e-3,  0.0,  0.0,  0.0},
			 {1e-3, 1e-2,  0.0, 10.0, 1e-1,  0.0, 1e-3, 1e-4,  0.0},
			 {1e-4, 1e-3, 1e-2, 1e-1, 10.0, 1e-1, 1e-2, 1e-3, 1e-4},
			 { 0.0, 1e-4, 1e-3,  0.0, 1e-1, 10.0,  0.0, 1e-2, 1e-3},
			 { 0.0,  0.0,  0.0, 1e-3, 1e-2,  0.0, 10.0, 1e-1,  0.0},
			 { 0.0,  0.0,  0.0, 1e-4, 1e-3, 1e-2, 1e-1, 10.0, 1e-1},
			 { 0.0,  0.0,  0.0,  0.0, 1e-4, 1e-3,  0.0, 1e-1, 10.0},
		};

		std::vector<double_t> x = { 1.0, 2.0, 3.0, 8.0, 6.0, 1.0, 2.0, 4.0, 1.0 };
		std::vector<double_t> b = { 10.2086,
								   20.4861,
								   30.261,
								   80.6234,
								   60.9562,
								   10.6442,
								   20.468,
								   40.3168,
								   10.4016 };

	public:


		TEST_METHOD_INITIALIZE(ComponentsInitialize)
		{
			accuracy = 1e-13;
		}

		TEST_METHOD_CLEANUP(ComponentsCleanup)
		{
		}

		TEST_METHOD(TestCreateEmptyMatrix)
		{
			DenseMatrix M;
			decltype(M.get_size()) expected = 0;
			Assert::AreEqual(M.get_size(), expected);
		}

		TEST_METHOD(TestCreateMatrix)
		{
			DenseMatrix M(matrix_template.size());
			for (size_t i(0); i < M.get_size(); ++i)
				for (size_t j(0); j < M.get_size(); ++j)
					M(i, j) = matrix_template[i][j];
			decltype(M.get_size()) expected = 9;
			Assert::AreEqual(M.get_size(), expected);
		}

		TEST_METHOD(TestMatrixGettersAndSetters)
		{
			DenseMatrix M(matrix_template.size());
			for (size_t i(0); i < M.get_size(); ++i)
				for (size_t j(0); j < M.get_size(); ++j)
					M(i, j) = matrix_template[i][j];
			
			for (size_t i(0); i < M.get_size(); ++i)
				for (size_t j(0); j < M.get_size(); ++j)
					if (abs(M(i, j) - matrix_template[i][j]) >= accuracy) {
						std::string msg = std::to_string(i) + " " + std::to_string(j) + "\n";
						std::string msg1 = std::to_string(M(i, j)) + " " + std::to_string(matrix_template[i][j]) + "\n";
						Logger::WriteMessage(msg.c_str());
						Logger::WriteMessage(msg1.c_str());
						Assert::Fail();
					}
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestMatrixAndVectorMultiplication)
		{
			DenseMatrix M(matrix_template.size());
			for (size_t i(0); i < M.get_size(); ++i)
				for (size_t j(0); j < M.get_size(); ++j)
					M(i, j) = matrix_template[i][j];

			Vector v(x.size());
			for (size_t i(0); i < x.size(); ++i) v(i) = x[i];
			decltype(v) ans = M * v;
			for (size_t i(0); i < ans.get_size(); ++i)
				if (abs(ans(i) - b[i]) >= accuracy)
				{
					std::string msg = std::to_string(i) + "\n";
					std::string delt = std::to_string(abs(ans(i) - b[i]));
					Logger::WriteMessage(msg.c_str());
					Logger::WriteMessage(delt.c_str());
					Assert::Fail();
				}
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestScalarAndMatrixMultiplication)
		{
			DenseMatrix M(matrix_template.size());
			for (size_t i(0); i < M.get_size(); ++i)
				for (size_t j(0); j < M.get_size(); ++j)
					M(i, j) = matrix_template[i][j];

			double_t c = 2.0;
			decltype(auto) res = c * M;
			for (size_t i(0); i < 9; ++i)
				for (size_t j(0); j < 9; ++j)
					if (abs(c * M(i, j) - res(i, j)) >= accuracy) Assert::Fail();
			Assert::IsTrue(true);
		}


		TEST_METHOD(TestMatrixAndMatrixAddition)
		{
			DenseMatrix M(matrix_template.size());
			for (size_t i(0); i < M.get_size(); ++i)
				for (size_t j(0); j < M.get_size(); ++j)
					M(i, j) = matrix_template[i][j];

			double_t c = 3.0;
			decltype(auto) M1 = c * M;

			decltype(auto) res = M + M1;

			for (size_t i(0); i < 9; ++i)
				for (size_t j(0); j < 9; ++j)
					if (abs(res(i, j) - (M1(i, j) + M(i, j))) >= accuracy) Assert::Fail();
			Assert::IsTrue(true);
		}

		TEST_METHOD(TestMatrixAndMatrixSubstraction)
		{
			DenseMatrix M(matrix_template.size());
			for (size_t i(0); i < M.get_size(); ++i)
				for (size_t j(0); j < M.get_size(); ++j)
					M(i, j) = matrix_template[i][j];
			double_t c = 3.0;
			decltype(auto) M1 = c * M;
			decltype(auto) res = M - M1;
			for (size_t i(0); i < 9; ++i)
				for (size_t j(0); j < 9; ++j)
					if (abs(res(i, j) - (M(i, j) - M1(i, j))) >= accuracy) Assert::Fail();
			Assert::IsTrue(true);
		}

	};
}