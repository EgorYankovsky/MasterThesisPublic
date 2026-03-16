#pragma once

#include <array>
#include <cfloat>

//#include "Function.h"

using vector = std::array<double, 3>;
using matrix = std::array<std::array<double, 3>, 3>;
using cube = std::array<double, 8>;

namespace coordinates_converter {

#pragma region 3DimFunctions
    inline static double dxde(const double& var_eps, const double& nu, const double& khi, const cube& x);
    inline static double dxdn(const double& var_eps, const double& nu, const double& khi, const cube& x);
    inline static double dxdc(const double& var_eps, const double& nu, const double& khi, const cube& x);


    inline static double dyde(const double& var_eps, const double& nu, const double& khi, const cube& y);
    inline static double dydn(const double& var_eps, const double& nu, const double& khi, const cube& y);
    inline static double dydc(const double& var_eps, const double& nu, const double& khi, const cube& y);

    inline static double dzde(const double& var_eps, const double& nu, const double& khi, const cube& z);
    inline static double dzdn(const double& var_eps, const double& nu, const double& khi, const cube& z);
    inline static double dzdc(const double& var_eps, const double& nu, const double& khi, const cube& z);

    inline static double F1(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _x);

    inline static double dF1deps(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _x);
    inline static double dF1deta(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _x);
    inline static double dF1dzeta(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _x);

    inline static double F2(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _y);

    inline static double dF2deps(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _y);
    inline static double dF2deta(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _y);
    inline static double dF2dzeta(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _y);

    inline static double F3(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _z);

    inline static double dF3deps(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _z);
    inline static double dF3deta(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _z);
    inline static double dF3dzeta(const double& var_eps, const double& nu, const double& khi, const cube& cfs, const double& _z);
#pragma endregion

    class Jacobian {
    public:
        static matrix find_inverse(double var_eps, double nu, double khi,
            cube cfs_x, cube cfs_y, cube cfs_z);

        static matrix find_transposed(double var_eps, double nu, double khi,
            cube cfs_x, cube cfs_y, cube cfs_z);
    };

    static void solve_gauss(matrix& A, vector& b, vector& solution);

    vector convert_from_xyz(double x0, double y0, double z0,
        const cube& x, const cube& y, const cube& z,
        double _eps = 1e-6, double max_iter = 1'000);
}	// namespace coordinates_converter.