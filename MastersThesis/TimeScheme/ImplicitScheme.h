#pragma once

#include "ITimeScheme.h"

class ImplicitScheme final : public ITimeScheme {
private:
    void basis_1(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void basis_2(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void basis_3(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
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
                                  CylindricalMesh* mesh, double_t current_time);
    void apply_initial_conditions(std::vector<GlobalVector>* solutions, 
                                  CartesianMesh* mesh, double_t current_time);

public:
    ImplicitScheme(int16_t time_basis) { this->_time_basis = time_basis; }
    ~ImplicitScheme() {};

    void apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
               CylindricalMesh* mesh, TimeMesh* time_mesh,
               std::vector<GlobalVector>* solutions, size_t& time_iter) override;

    void apply(GlobalMatrix& A, const GlobalMatrix& M, GlobalVector& b,
               CartesianMesh* mesh, TimeMesh* time_mesh,
               std::vector<GlobalVector>* solutions, size_t& time_iter) override;
};