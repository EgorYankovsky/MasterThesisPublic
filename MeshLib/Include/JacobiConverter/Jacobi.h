#pragma once
#include "pch.h"
#include <iostream>

typedef std::array<std::array<double_t, 3>, 3> matrix3x3;
typedef std::array<double_t, 3> vector3;

namespace additional_functions {
    static auto dxde(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& x) noexcept -> double_t {
        return 0.125 * ((1.0 - nu) * (1.0 - khi) * (x[1] - x[0]) + (1.0 + nu) * (1.0 - khi) * (x[3] - x[2]) +
                        (1.0 - nu) * (1.0 + khi) * (x[5] - x[4]) + (1.0 + nu) * (1.0 + khi) * (x[7] - x[6]));
    }

    static auto dxdn(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& x) noexcept -> double_t {
        return 0.125 * ((1.0 - var_eps) * (1.0 - khi) * (x[2] - x[0]) + (1.0 + var_eps) * (1.0 - khi) * (x[3] - x[1]) +
                        (1.0 - var_eps) * (1.0 + khi) * (x[6] - x[4]) + (1.0 + var_eps) * (1.0 + khi) * (x[7] - x[5]));
    }

    static auto dxdc(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& x) noexcept -> double_t {
        return 0.125 * ((1.0 - var_eps) * (1.0 - nu) * (x[4] - x[0]) + (1.0 + var_eps) * (1.0 - nu) * (x[5] - x[1]) +
                        (1.0 - var_eps) * (1.0 + nu) * (x[6] - x[2]) + (1.0 + var_eps) * (1.0 + nu) * (x[7] - x[3]));
    }



    static auto dyde(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& y) noexcept -> double_t {
        return 0.125 * ((1.0 - nu) * (1.0 - khi) * (y[1] - y[0]) + (1.0 + nu) * (1.0 - khi) * (y[3] - y[2]) +
                        (1.0 - nu) * (1.0 + khi) * (y[5] - y[4]) + (1.0 + nu) * (1.0 + khi) * (y[7] - y[6]));
    }

    static auto dydn(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& y) noexcept -> double_t {
        return 0.125 * ((1.0 - var_eps) * (1.0 - khi) * (y[2] - y[0]) + (1.0 + var_eps) * (1.0 - khi) * (y[3] - y[1]) +
                        (1.0 - var_eps) * (1.0 + khi) * (y[6] - y[4]) + (1.0 + var_eps) * (1.0 + khi) * (y[7] - y[5]));
    }

    static auto dydc(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& y) noexcept -> double_t {
        return 0.125 * ((1.0 - var_eps) * (1.0 - nu) * (y[4] - y[0]) + (1.0 + var_eps) * (1.0 - nu) * (y[5] - y[1]) +
                        (1.0 - var_eps) * (1.0 + nu) * (y[6] - y[2]) + (1.0 + var_eps) * (1.0 + nu) * (y[7] - y[3]));
    }



    static auto dzde(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& z) noexcept -> double_t {
        return 0.125 * ((1.0 - nu) * (1.0 - khi) * (z[1] - z[0]) + (1.0 + nu) * (1.0 - khi) * (z[3] - z[2]) +
                        (1.0 - nu) * (1.0 + khi) * (z[5] - z[4]) + (1.0 + nu) * (1.0 + khi) * (z[7] - z[6]));
    }

    static auto dzdn(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& z) noexcept -> double_t {
        return 0.125 * ((1.0 - var_eps) * (1.0 - khi) * (z[2] - z[0]) + (1.0 + var_eps) * (1.0 - khi) * (z[3] - z[1]) +
                        (1.0 - var_eps) * (1.0 + khi) * (z[6] - z[4]) + (1.0 + var_eps) * (1.0 + khi) * (z[7] - z[5]));
    }

    static auto dzdc(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& z) noexcept -> double_t {
        return 0.125 * ((1.0 - var_eps) * (1.0 - nu) * (z[4] - z[0]) + (1.0 + var_eps) * (1.0 - nu) * (z[5] - z[1]) +
                        (1.0 - var_eps) * (1.0 + nu) * (z[6] - z[2]) + (1.0 + var_eps) * (1.0 + nu) * (z[7] - z[3]));
    }

    static auto F1(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _x) noexcept -> double_t {
        return cfs[0] + cfs[1] * var_eps + cfs[2] * nu + cfs[3] * khi +
               cfs[4] * var_eps * nu + cfs[5] * var_eps * khi + cfs[6] * nu * khi +
               cfs[7] * var_eps * nu * khi - 8.0 * _x;
    }

    static auto dF1deps(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _x) noexcept -> double_t {
        return cfs[1] + cfs[4] * nu + cfs[5] * khi + cfs[7] * nu * khi;
    }

    static auto dF1dnu(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _x) noexcept -> double_t {
        return cfs[2] + cfs[4] * var_eps + cfs[6] * khi + cfs[7] * var_eps * khi;
    }

    static auto dF1dkhi(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _x) noexcept -> double_t {
        return cfs[3] + cfs[5] * var_eps + cfs[6] * nu + cfs[7] * var_eps * nu;
    }

    static auto F2(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _y) noexcept -> double_t {
        return cfs[0] + cfs[1] * var_eps + cfs[2] * nu + cfs[3] * khi +
               cfs[4] * var_eps * nu + cfs[5] * var_eps * khi + cfs[6] * nu * khi +
               cfs[7] * var_eps * nu * khi - 8.0 * _y;
    }

    static auto dF2deps(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _y) noexcept -> double_t {
        return cfs[1] + cfs[4] * nu + cfs[5] * khi + cfs[7] * nu * khi;
    }

    static auto dF2dnu(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _y) noexcept -> double_t {
        return cfs[2] + cfs[4] * var_eps + cfs[6] * khi + cfs[7] * var_eps * khi;
    }

    static auto dF2dkhi(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _y) noexcept -> double_t {
        return cfs[3] + cfs[5] * var_eps + cfs[6] * nu + cfs[7] * var_eps * nu;
    }

    static auto F3(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _z) noexcept -> double_t {
        return cfs[0] + cfs[1] * var_eps + cfs[2] * nu + cfs[3] * khi +
               cfs[4] * var_eps * nu + cfs[5] * var_eps * khi + cfs[6] * nu * khi +
               cfs[7] * var_eps * nu * khi - 8.0 * _z;
    }

    static auto dF3deps(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _z) noexcept -> double_t {
        return cfs[1] + cfs[4] * nu + cfs[5] * khi + cfs[7] * nu * khi;
    }

    static auto dF3dnu(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _z) noexcept -> double_t {
        return cfs[2] + cfs[4] * var_eps + cfs[6] * khi + cfs[7] * var_eps * khi;
    }

    static auto dF3dkhi(double_t var_eps, double_t nu, double_t khi, const std::array<double_t, 8>& cfs, double_t _z) noexcept -> double_t {
        return cfs[3] + cfs[5] * var_eps + cfs[6] * nu + cfs[7] * var_eps * nu;
    }
}

static void solve_gauss(matrix3x3& A, vector3& b, vector3& solution) {
    const int n = 3;

    for (int k = 0; k < n; ++k) {
        int max_row = k;
        double max_val = std::abs(A[k][k]);
        for (int i = k + 1; i < n; ++i) {
            if (std::abs(A[i][k]) > max_val) {
                max_val = std::abs(A[i][k]);
                max_row = i;
            }
        }

        if (max_row != k) {
            std::swap(A[k], A[max_row]);
            std::swap(b[k], b[max_row]);
        }

        for (int i = k + 1; i < n; ++i) {
            double factor = A[i][k] / A[k][k];
            for (int j = k; j < n; ++j)
                A[i][j] -= factor * A[k][j];
            b[i] -= factor * b[k];
        }
    }

    for (int i = n - 1; i >= 0; --i) {
        solution[i] = b[i];
        for (int j = i + 1; j < n; ++j)
            solution[i] -= A[i][j] * solution[j];
        solution[i] /= A[i][i];
    }
}


static std::array<double_t, 3> find_eps_nu_khi(const std::array<double_t, 8>& x, const std::array<double_t, 8>& y, const std::array<double_t, 8>& z,
                                        double_t _x, double_t _y, double_t _z,
                                        double_t _eps = 1e-6, double_t _eps_beta = 1e-3, double_t max_iter = 1'000) {
    std::array<double_t, 3> ans;

    std::array<double_t, 8> cfs_x{  x[0] + x[1] + x[2] + x[3] + x[4] + x[5] + x[6] + x[7], // * 1
                                   -x[0] + x[1] - x[2] + x[3] - x[4] + x[5] - x[6] + x[7], // * eps
                                   -x[0] - x[1] + x[2] + x[3] - x[4] - x[5] + x[6] + x[7], // * eta
                                   -x[0] - x[1] - x[2] - x[3] + x[4] + x[5] + x[6] + x[7], // * zeta
                                    x[0] - x[1] - x[2] + x[3] + x[4] - x[5] - x[6] + x[7], // * eps eta
                                    x[0] - x[1] + x[2] - x[3] - x[4] + x[5] - x[6] + x[7], // * eps zeta
                                    x[0] + x[1] - x[2] - x[3] - x[4] - x[5] + x[6] + x[7], // * eta zeta
                                   -x[0] + x[1] + x[2] - x[3] + x[4] - x[5] - x[6] + x[7]  // * eps eta zeta
    };

    std::array<double_t, 8> cfs_y{  y[0] + y[1] + y[2] + y[3] + y[4] + y[5] + y[6] + y[7],
                                   -y[0] + y[1] - y[2] + y[3] - y[4] + y[5] - y[6] + y[7],
                                   -y[0] - y[1] + y[2] + y[3] - y[4] - y[5] + y[6] + y[7],
                                   -y[0] - y[1] - y[2] - y[3] + y[4] + y[5] + y[6] + y[7],
                                    y[0] - y[1] - y[2] + y[3] + y[4] - y[5] - y[6] + y[7],
                                    y[0] - y[1] + y[2] - y[3] - y[4] + y[5] - y[6] + y[7],
                                    y[0] + y[1] - y[2] - y[3] - y[4] - y[5] + y[6] + y[7],
                                   -y[0] + y[1] + y[2] - y[3] + y[4] - y[5] - y[6] + y[7] };

    std::array<double_t, 8> cfs_z{  z[0] + z[1] + z[2] + z[3] + z[4] + z[5] + z[6] + z[7],
                                   -z[0] + z[1] - z[2] + z[3] - z[4] + z[5] - z[6] + z[7],
                                   -z[0] - z[1] + z[2] + z[3] - z[4] - z[5] + z[6] + z[7],
                                   -z[0] - z[1] - z[2] - z[3] + z[4] + z[5] + z[6] + z[7],
                                    z[0] - z[1] - z[2] + z[3] + z[4] - z[5] - z[6] + z[7],
                                    z[0] - z[1] + z[2] - z[3] - z[4] + z[5] - z[6] + z[7],
                                    z[0] + z[1] - z[2] - z[3] - z[4] - z[5] + z[6] + z[7],
                                   -z[0] + z[1] + z[2] - z[3] + z[4] - z[5] - z[6] + z[7] };

    double_t var_eps = 0.0; double_t nu = 0.0; double_t khi = 0.0;

    size_t current_iter = 0; double_t current_eps = DBL_MAX;

    // Matrix and vector for gauss solver.
    std::array<std::array<double_t, 3>, 3> matrix; std::array<double_t, 3> vector;

    const double_t v0_1 = additional_functions::F1(var_eps, nu, khi, cfs_x, _x);
    const double_t v0_2 = additional_functions::F2(var_eps, nu, khi, cfs_y, _y);
    const double_t v0_3 = additional_functions::F3(var_eps, nu, khi, cfs_z, _z);

    double_t vi_1 = v0_1;
    double_t vi_2 = v0_2;
    double_t vi_3 = v0_3;

    double_t beta = 1.0;
    // Solving process.
    while (current_eps > _eps && beta > _eps_beta && current_iter < max_iter) {
        matrix[0][0] = additional_functions::dF1deps(var_eps, nu, khi, cfs_x, _x);
        matrix[1][0] = additional_functions::dF2deps(var_eps, nu, khi, cfs_y, _y);
        matrix[2][0] = additional_functions::dF3deps(var_eps, nu, khi, cfs_z, _z);

        matrix[0][1] = additional_functions::dF1dnu(var_eps, nu, khi, cfs_x, _x);
        matrix[1][1] = additional_functions::dF2dnu(var_eps, nu, khi, cfs_y, _y);
        matrix[2][1] = additional_functions::dF3dnu(var_eps, nu, khi, cfs_z, _z);

        matrix[0][2] = additional_functions::dF1dkhi(var_eps, nu, khi, cfs_x, _x);
        matrix[1][2] = additional_functions::dF2dkhi(var_eps, nu, khi, cfs_y, _y);
        matrix[2][2] = additional_functions::dF3dkhi(var_eps, nu, khi, cfs_z, _z);

        vector[0] = -additional_functions::F1(var_eps, nu, khi, cfs_x, _x);
        vector[1] = -additional_functions::F2(var_eps, nu, khi, cfs_y, _y);
        vector[2] = -additional_functions::F3(var_eps, nu, khi, cfs_z, _z);

        std::array<double_t, 3> delta_x;
        solve_gauss(matrix, vector, delta_x);

        double_t v_1 = additional_functions::F1(var_eps + beta * delta_x[0], nu + beta * delta_x[1], khi + beta * delta_x[2], cfs_x, _x);
        double_t v_2 = additional_functions::F2(var_eps + beta * delta_x[0], nu + beta * delta_x[1], khi + beta * delta_x[2], cfs_y, _y);
        double_t v_3 = additional_functions::F3(var_eps + beta * delta_x[0], nu + beta * delta_x[1], khi + beta * delta_x[2], cfs_z, _z);
        var_eps += beta * delta_x[0]; nu += beta * delta_x[1]; khi += beta * delta_x[2];
        current_eps = sqrt(v_1 * v_1 + v_2 * v_2 + v_3 * v_3) / sqrt(v0_1 * v0_1 + v0_2 * v0_2 + v0_3 * v0_3);
#ifndef DEBUG
        std::cout << "Iteration: " << current_iter << " eps: " << current_eps << " beta: " << beta << std::endl;
        std::cout << "Var eps: " << var_eps << " nu: " << nu << " khi: " << khi << std::endl;
#endif
        //beta /= 2;
        current_iter++;
    }
    ans[0] = var_eps; ans[1] = nu; ans[2] = khi;
    return ans;
}