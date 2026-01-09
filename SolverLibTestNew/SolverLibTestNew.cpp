#include "pch.h"
#include <Solvers.h>
#include "CppUnitTest.h"
#include <mkl.h>
#include <mkl_pardiso.h>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace SolverLibTestNew
{
	TEST_CLASS(DirectSolverLibTest)
	{
	private:
		double_t difference_accuracy;

		std::shared_ptr<DenseMatrix> M;
		Vector X;
		Vector B;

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

		std::vector<double_t> _x = { 1.0, 2.0, 3.0, 8.0, 6.0, 1.0, 2.0, 4.0, 1.0 };
		std::vector<double_t> _b = { 10.2086,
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
			M = std::make_shared<DenseMatrix>(matrix_template.size());
			for (size_t i(0); i < M->get_size(); ++i)
				for (size_t j(0); j < M->get_size(); ++j)
					M->set_value(i, j, matrix_template[i][j]);

			X = Vector::create(_x);
			B = Vector::create(_b);

			difference_accuracy = 1e-13;
		}

		TEST_METHOD_CLEANUP(ComponentsCleanup) { }

		TEST_METHOD(TestGauss)
		{
			try
			{
				decltype(auto) slvr = std::make_shared<Gauss>();
				decltype(auto) result = slvr->solve(*M, B);
				if (result.get_size() != X.get_size()) {
					Logger::WriteMessage("Wrong result dimension.\n");
					Assert::Fail();
				}
				for (size_t i(0); i < result.get_size(); ++i) {
					decltype(auto) diff = abs(result(i) - X(i));
					if (diff > difference_accuracy) {
						std::string msg = "Result with index " + std::to_string(i) + " out of accuracy\n.";
						std::string msg1 = std::to_string(diff) + "\n";
						Logger::WriteMessage(msg.c_str());
						Logger::WriteMessage(msg1.c_str());
						Assert::Fail();
					}
				}
				Assert::IsTrue(true);
			}
			catch (const std::exception& ex)
			{
				Logger::WriteMessage(ex.what());
				Assert::Fail();
			}
		}
	};


    TEST_CLASS(IterativeSolverLibTest)
    {
    private:
        double_t difference_accuracy;
        double_t eps;
        size_t max_iter;

        std::vector<size_t> ig;
        std::vector<size_t> jg;

        std::vector<double_t> di;
        std::vector<double_t> al;
        std::vector<double_t> au;

        SparseMatrix M;
        Vector X;
        Vector B;

        std::vector<double_t> _x = { 1.0, 2.0, 3.0, 8.0, 6.0, 1.0, 2.0, 4.0, 1.0 };
        std::vector<double_t> _b = { 10.2086,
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

            M = SparseMatrix::create(al, au, di, ig, jg);
            X = Vector::create(_x);
            B = Vector::create(_b);
            eps = 1e-20;
            difference_accuracy = 1e-9;
            max_iter = 100'000;
        }

        TEST_METHOD_CLEANUP(ComponentsCleanup) {}


        BEGIN_TEST_METHOD_ATTRIBUTE(TestCholeskyLOS)
            TEST_IGNORE()
        END_TEST_METHOD_ATTRIBUTE()
        TEST_METHOD(TestCholeskyLOS)
        {
            try
            {
                std::shared_ptr<ISparseMatrixSolver> slvr = std::make_shared<CholeskyLOS>(eps, max_iter);
                decltype(auto) result = slvr->solve(M, B);
                if (result.get_size() != X.get_size()) {
                    Logger::WriteMessage("Wrong result dimension.\n");
                    Assert::Fail();
                }
                for (size_t i(0); i < result.get_size(); ++i) {
                    decltype(auto) diff = abs(result(i) - X(i));
                    if (diff > difference_accuracy) {
                        std::string msg = "Result with index " + std::to_string(i) + " out of accuracy\n.";
                        std::string msg1 = std::to_string(diff) + "\n";
                        Logger::WriteMessage(msg.c_str());
                        Logger::WriteMessage(msg1.c_str());
                        Assert::Fail();
                    }
                }
                Assert::IsTrue(true);
            }
            catch (const std::exception& ex)
            {
                Logger::WriteMessage(ex.what());
                Assert::Fail();
            }
        }

        TEST_METHOD(TestLOS)
        {
            try
            {
                std::shared_ptr<ISparseMatrixSolver> slvr = std::make_shared<LOS>(eps, max_iter);
                decltype(auto) result = slvr->solve(M, B);
                if (result.get_size() != X.get_size()) {
                    Logger::WriteMessage("Wrong result dimension.\n");
                    Assert::Fail();
                }
                for (size_t i(0); i < result.get_size(); ++i) {
                    decltype(auto) diff = abs(result(i) - X(i));
                    if (diff > difference_accuracy) {
                        std::string msg = "Result with index " + std::to_string(i) + " out of accuracy.\n";
                        std::string msg1 = std::to_string(diff) + "\n";
                        Logger::WriteMessage(msg.c_str());
                        Logger::WriteMessage(msg1.c_str());
                        Assert::Fail();
                    }
                }
                Assert::IsTrue(true);
            }
            catch (const std::exception& ex)
            {
                Logger::WriteMessage(ex.what());
                Assert::Fail();
            }
        }

        TEST_METHOD(TestLULOS)
        {
            try
            {
                std::shared_ptr<ISparseMatrixSolver> slvr = std::make_shared<LULOS>(eps, max_iter);
                decltype(auto) result = slvr->solve(M, B);
                if (result.get_size() != X.get_size()) {
                    Logger::WriteMessage("Wrong result dimension.\n");
                    Assert::Fail();
                }
                for (size_t i(0); i < result.get_size(); ++i) {
                    decltype(auto) diff = abs(result(i) - X(i));
                    if (diff > difference_accuracy) {
                        std::string msg = "Result with index " + std::to_string(i) + " out of accuracy\n.";
                        std::ostringstream oss;
                        oss << std::scientific << diff;
                        std::string msg1 = oss.str() + "\n";
                        Logger::WriteMessage(msg.c_str());
                        Logger::WriteMessage(msg1.c_str());
                        Assert::Fail();
                    }
                }
                Assert::IsTrue(true);
            }
            catch (const std::exception& ex)
            {
                Logger::WriteMessage(ex.what());
                Assert::Fail();
            }
        }

        TEST_METHOD(TestMCG)
        {
            try
            {
                std::shared_ptr<ISparseMatrixSolver> slvr = std::make_shared<MCG>(eps, max_iter);
                decltype(auto) result = slvr->solve(M, B);
                if (result.get_size() != X.get_size()) {
                    Logger::WriteMessage("Wrong result dimension.\n");
                    Assert::Fail();
                }
                for (size_t i(0); i < result.get_size(); ++i) {
                    decltype(auto) diff = abs(result(i) - X(i));
                    if (diff > difference_accuracy) {
                        std::string msg = "Result with index " + std::to_string(i) + " out of accuracy\n.";
                        std::string msg1 = std::to_string(diff) + "\n";
                        Logger::WriteMessage(msg.c_str());
                        Logger::WriteMessage(msg1.c_str());
                        Assert::Fail();
                    }
                }
                Assert::IsTrue(true);
            }
            catch (const std::exception& ex)
            {
                Logger::WriteMessage(ex.what());
                Assert::Fail();
            }
        }
    };

    TEST_CLASS(SolversDLL) {
    private:
        double_t difference_accuracy;
        double_t eps;
        size_t max_iter;

        std::vector<size_t> ig;
        std::vector<size_t> jg;

        std::vector<double_t> di;
        std::vector<double_t> al;
        std::vector<double_t> au;

        SparseMatrix M;
        Vector X;
        Vector B;

        std::vector<double_t> _x = { 1.0, 2.0, 3.0, 8.0, 6.0, 1.0, 2.0, 4.0, 1.0 };
        std::vector<double_t> _b = { 10.2086,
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

            M = SparseMatrix::create(al, au, di, ig, jg);
            X = Vector::create(_x);
            B = Vector::create(_b);
            eps = 1e-20;
            difference_accuracy = 1e-9;
            max_iter = 100'000;
        }


        TEST_METHOD(TestLOS)
        {
            try
            {
                std::shared_ptr<ISparseMatrixSolver> slvr = std::make_shared<LOS>(eps, max_iter);
                decltype(auto) result = slvr->solve(M, B);
                if (result.get_size() != X.get_size()) {
                    Logger::WriteMessage("Wrong result dimension.\n");
                    Assert::Fail();
                }
                for (size_t i(0); i < result.get_size(); ++i) {
                    decltype(auto) diff = abs(result(i) - X(i));
                    if (diff > difference_accuracy) {
                        std::string msg = "Result with index " + std::to_string(i) + " out of accuracy.\n";
                        std::string msg1 = std::to_string(diff) + "\n";
                        Logger::WriteMessage(msg.c_str());
                        Logger::WriteMessage(msg1.c_str());
                        Assert::Fail();
                    }
                }
                Assert::IsTrue(true);
            }
            catch (const std::exception& ex)
            {
                Logger::WriteMessage(ex.what());
                Assert::Fail();
            }
        }

        TEST_METHOD(TestMCG)
        {
            try
            {
                std::shared_ptr<ISparseMatrixSolver> slvr = std::make_shared<MCG>(eps, max_iter);
                decltype(auto) result = slvr->solve(M, B);
                if (result.get_size() != X.get_size()) {
                    Logger::WriteMessage("Wrong result dimension.\n");
                    Assert::Fail();
                }
                for (size_t i(0); i < result.get_size(); ++i) {
                    decltype(auto) diff = abs(result(i) - X(i));
                    if (diff > difference_accuracy) {
                        std::string msg = "Result with index " + std::to_string(i) + " out of accuracy\n.";
                        std::string msg1 = std::to_string(diff) + "\n";
                        Logger::WriteMessage(msg.c_str());
                        Logger::WriteMessage(msg1.c_str());
                        Assert::Fail();
                    }
                }
                Assert::IsTrue(true);
            }
            catch (const std::exception& ex)
            {
                Logger::WriteMessage(ex.what());
                Assert::Fail();
            }
        }


    };

    /*
    TEST_CLASS(AdditionalSolverLibTest)
    {
    private:
        double_t difference_accuracy;
        double_t eps;
        size_t max_iter = 100'000;

        std::vector<size_t> ig;
        std::vector<size_t> jg;

        std::vector<double_t> di;
        std::vector<double_t> al;
        std::vector<double_t> au;

        SparseMatrix M;
        Vector X;
        Vector B;

        std::vector<double_t> _x = { 1.0, 2.0, 3.0, 8.0, 6.0, 1.0, 2.0, 4.0, 1.0 };
        std::vector<double_t> _b = { 10.2086,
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
            mkl_set_num_threads(1);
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

            M = SparseMatrix::create(al, au, di, ig, jg);
            X = Vector::create(_x);
            B = Vector::create(_b);
            eps = 1e-15;
            difference_accuracy = 1e-13;
        }

        TEST_METHOD_CLEANUP(ComponentsCleanup) {}

        TEST_METHOD(TestPardiso)
        {
            try
            {
                std::shared_ptr<ISolver> slvr = std::make_shared<PardisoSolver>(eps, max_iter);
                decltype(auto) result = slvr->solve(M, B);
                if (result.get_size() != X.get_size()) {
                    Logger::WriteMessage("Wrong result dimension.\n");
                    Assert::Fail();
                }
                for (size_t i(0); i < result.get_size(); ++i) {
                    decltype(auto) diff = abs(result(i) - X(i));
                    if (diff > difference_accuracy) {
                        std::string msg = "Result with index " + std::to_string(i) + " out of accuracy\n.";
                        std::string msg1 = std::to_string(diff) + "\n";
                        Logger::WriteMessage(msg.c_str());
                        Logger::WriteMessage(msg1.c_str());
                        Assert::Fail();
                    }
                }
                Assert::IsTrue(true);
            }
            catch (const std::exception& ex)
            {
                Logger::WriteMessage(ex.what());
                Assert::Fail();
            }
        }
    };
    */
    
}