#include <iostream>
#include <Solvers.h>
#include <mkl.h>
#include <mkl_pardiso.h>
#include <filesystem>
//#include <LoggersHeader.h>
#include <string>

const double_t difference_accuracy = 1e-9;
const double_t eps = 1e-20;
const size_t max_iter = 100'000;

std::vector<size_t> ig = { 0, 0, 1, 2, 4, 8, 11, 13, 17, 20 };
std::vector<size_t> jg = { 0,
                           1,
                           0, 1,
                           0, 1, 2, 3,
                           1, 2, 4,
                           3, 4,
                           3, 4, 5, 6,
                           4, 5, 7 };

const std::vector<double_t> di = { 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0, 10.0 };
const std::vector<double_t> al = { 1e-1,
                                   1e-1,
                                   1e-3, 1e-2,
                                   1e-4, 1e-3, 1e-2, 1e-1,
                                   1e-4, 1e-3, 1e-1,
                                   1e-3, 1e-2,
                                   1e-4, 1e-3, 1e-2, 1e-1,
                                   1e-4, 1e-3, 1e-1 };
const std::vector<double_t> au = { 1e-1,
                                   1e-1,
                                   1e-3, 1e-2,
                                   1e-4, 1e-3, 1e-2, 1e-1,
                                   1e-4, 1e-3, 1e-1,
                                   1e-3, 1e-2,
                                   1e-4, 1e-3, 1e-2, 1e-1,
                                   1e-4, 1e-3, 1e-1 };

const std::vector<double_t> _x = { 1.0, 2.0, 3.0, 8.0, 6.0, 1.0, 2.0, 4.0, 1.0 };
const std::vector<double_t> _b = { 10.2086,
                                   20.4861,
                                   30.261,
                                   80.6234,
                                   60.9562,
                                   10.6442,
                                   20.468,
                                   40.3168,
                                   10.4016 };


int main() {
    //decltype(auto) lgr = std::make_shared<ConsoleLogger>();
    SparseMatrix M = SparseMatrix::create(al, au, di, ig, jg);
    Vector X = Vector::create(_x);
    Vector B = Vector::create(_b);
    try {
        std::cout << FLT_EVAL_METHOD << std::endl;
        //decltype(auto) slvr = std::make_shared<PardisoSolver>(eps, max_iter);
        decltype(auto) slvr = std::make_shared<PardisoSolver>(eps, max_iter);
        decltype(auto) result = slvr->solve(M, B);
        for (size_t i(0); i < result.get_size(); ++i)
            std::cout << std::scientific << std::setprecision(15) << result(i) << std::endl;


        //if (result.get_size() != X.get_size()) {} //lgr->write_alert_message("Wrong result dimension.\n");
        //for (size_t i(0); i < result.get_size(); ++i) {
        //    decltype(auto) diff = abs(result(i) - X(i));
        //    if (diff > difference_accuracy) {
        //        std::string msg = "Result with index " + std::to_string(i) + " out of accuracy\n.";
        //        //lgr->write_alert_message(msg);
        //    }
        //}
    }
    catch (const std::exception& ex) {
        //lgr->write_alert_message(ex.what());
    }
	return 0;
}