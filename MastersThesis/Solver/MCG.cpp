#include "MCG.h"

GlobalVector MCG::solve(GlobalMatrix A, GlobalVector b) {
    GlobalVector x(b.get_size()); GlobalVector x_(b.get_size());
    GlobalVector r(b.get_size()); GlobalVector r_(b.get_size());
    GlobalVector z(b.get_size()); GlobalVector z_(b.get_size());
    double_t alph = 0.0; double_t beta = 0.0;

    r = b - A * x;
    z = r;

    int32_t iter = 0;
    do {
        x_ = x; z_ = z; r_ = r;

        alph = (r_ * r_) / ((A * z_) * z_);

        x = x_ + alph * z_;
        r = r_ - alph * (A * z_);

        beta = (r * r) / (r_ * r_);
        z = r + beta * z_;

        iter++;
        if (iter % 5 == 0) std::cout << std::scientific << std::setprecision(15) << r.norma() / b.norma() << std::endl;
    } while (iter < _max_iter && r.norma() / b.norma() >= _eps);
    std::cout << "MCG computation finished.\nTotal iterations: " << iter << ".\nResidual: " << r.norma() / b.norma() << std::endl;
    return x;
}