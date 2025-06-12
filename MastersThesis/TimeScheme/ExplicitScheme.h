#pragma once

#include "ITimeScheme.h"

class ExplicitScheme final : public ITimeScheme {
private:
    // Scalar 2D (r, z) FEM.
    void basis_1(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void basis_2(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void basis_3(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    // Vector 3D (x, y, z) FEM.
    void basis_1(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CartesianMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void basis_2(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CartesianMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void basis_3(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CartesianMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void apply_initial_conditions(std::vector<GlobalVector>* solutions,
                                  CartesianMesh* mesh, double_t current_time);

public:
    ExplicitScheme(int16_t time_basis) { this->_time_basis = time_basis; }
    ~ExplicitScheme() {};

    void apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
               CylindricalMesh* mesh, TimeMesh* time_mesh,
               std::vector<GlobalVector>* solutions, size_t& time_iter) override;

    void apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
               CartesianMesh* mesh, TimeMesh* time_mesh,
               std::vector<GlobalVector>* solutions, size_t& time_iter) override;
};