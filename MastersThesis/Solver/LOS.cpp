#include "LOS.h"

GlobalVector LOS::solve(GlobalMatrix A, GlobalVector b) {
    GlobalVector x(b.get_size());
    GlobalVector x_(b.get_size());
    
    GlobalVector r(b.get_size());
    GlobalVector r_(b.get_size());

    GlobalVector z(b.get_size());
    GlobalVector z_(b.get_size());

    GlobalVector p(b.get_size());
    GlobalVector p_(b.get_size());

    double_t alph = 0.0;
    double_t beta = 0.0;

    r = b - A * x;

    z = r;
    p = A * r;

    int iter = 0;
    do
    {
        x_ = x;
        z_ = z;
        r_ = r;
        p_ = p;

        alph = (p_ * r_) / (p_ * p_);

        x = x_ + alph * z_;
        r = r_ - alph * p_;

        beta = -1.0 * (p_ * (A * r)) / (p_ * p_);
        z = r + beta * z_;
        p = A * r + beta * p_;

        if (iter % 5 == 0) std::cout << std::scientific << std::setprecision(15) << r.norma() / b.norma() << std::endl;
        iter++;
    } while (iter < _max_iter && r.norma() / b.norma() >= _eps);
    std::cout << "LOS computation finished.\nTotal iterations: " << iter << ".\nResidual: " << r.norma() / b.norma() << std::endl;
    return x;
}

/*
public class LOS(int maxIter = 100_000, double eps = 1E-15) : ISolver
{
    private int _maxIter = maxIter;

    private double _eps = eps;

    public (GlobalVector, GlobalVector) Solve(GlobalMatrix A, GlobalVector b)
    {
        GlobalVector x = new(b.Size);
        GlobalVector x_ = new(b.Size);

        GlobalVector r = new(b.Size);
        GlobalVector r_ = new(b.Size);

        GlobalVector z = new(b.Size);
        GlobalVector z_ = new(b.Size);

        GlobalVector p = new(b.Size);
        GlobalVector p_ = new(b.Size);

        double alph = 0.0D;
        double beta = 0.0D;

        r = b - A * x;
        z = r;
        p = A * r;

        int iter = 0;
        do
        {
            x_ = x;
            z_ = z;
            r_ = r;
            p_ = p;

            alph = (p_ * r_) / (p_ * p_);

            x = x_ + alph * z_;
            r = r_ - alph * p_;

            beta = -1.0D * (p_ * (A * r)) / (p_ * p_);
            z = r + beta * z_;
            p = A * r + beta * p_;

            iter++;
            if (iter % 10 == 0)
                Console.WriteLine($"{r.Norma() / b.Norma():E15}");
        } while (iter < _maxIter && r.Norma() / b.Norma() >= _eps);

        Console.WriteLine(
        $@"Computing finished!
Total iterations: {iter}
Relative residuality: {r.Norma() / b.Norma():E15}");
        return (x, x_);
    }
}
*/