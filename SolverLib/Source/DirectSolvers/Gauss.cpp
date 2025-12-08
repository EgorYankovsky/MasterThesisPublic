#include "pch.h"
#include "../../Include/DirectSolvers/Gauss.h"

Vector Gauss::solve(const Matrix& A, const Vector& b) {
    //const size_t n = A.get_size();
    //if (n != b.get_size()) throw std::runtime_error("Matrix and vector sizes don't match");

    //Matrix A_copy(n); Vector b_copy(n);
    //for (size_t i = 0; i < n; ++i) {
    //    for (size_t j = 0; j < n; ++j) {
    //        A_copy(i, j) = A(i, j);
    //    }
    //    b_copy(i) = b(i);
    //}

    //for (size_t k = 0; k < n; ++k) {
    //    for (size_t ii(0); ii < 7; ++ii) {
    //        for (size_t jj(0); jj < 7; ++jj) {
    //            std::cout << A_copy(ii, jj) << " ";
    //        }
    //        std::cout << b_copy(ii) << std::endl;
    //    }



    //    size_t max_row = k;
    //    double_t max_val = std::abs(A_copy(k, k));
    //    for (size_t i = k + 1; i < n; ++i) {
    //        if (std::abs(A_copy(i, k)) > max_val) {
    //            max_val = std::abs(A_copy(i, k));
    //            max_row = i;
    //        }
    //    }
    //    if (max_row != k) {
    //        for (size_t j = k; j < n; ++j) std::swap(A_copy(k, j), A_copy(max_row, j));
    //        std::swap(b_copy(k), b_copy(max_row));
    //    }

    //    //if (std::abs(A_copy(k, k)) < 1e-12) throw std::runtime_error("Matrix is singular or nearly singular");

    //    double_t pivot = A_copy(k, k);
    //    for (size_t j = k; j < n; ++j) A_copy(k, j) /= pivot;
    //    b_copy(k) /= pivot;

    //    for (size_t i = k + 1; i < n; ++i) {
    //        double_t factor = A_copy(i, k);
    //        for (size_t j = k; j < n; ++j) A_copy(i, j) -= factor * A_copy(k, j);
    //        b_copy(i) -= factor * b_copy(k);
    //    }
    //}

    //Vector x(n);
    //for (int k = n - 1; k >= 0; --k) {
    //    x(k) = b_copy(k);
    //    for (size_t j = k + 1; j < n; ++j) x(k) -= A_copy(k, j) * x(j);
    //}
    //
    //return x;
    return Vector();
}
