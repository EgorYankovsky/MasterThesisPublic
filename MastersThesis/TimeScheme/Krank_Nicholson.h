#pragma once

#include "ITimeScheme.h"

class Krank_NicholsonScheme final : public ITimeScheme {
private:
    void basis_1(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void basis_2(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
    void basis_3(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b,
                 CylindricalMesh* mesh, TimeMesh* time_mesh,
                 std::vector<GlobalVector>* solutions, size_t& time_iter);
public:
    Krank_NicholsonScheme(int16_t time_basis) { this->_time_basis = time_basis; }
    ~Krank_NicholsonScheme() {};

    void apply(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b,
               CylindricalMesh* mesh, TimeMesh* time_mesh, 
               std::vector<GlobalVector>* solutions, size_t& time_iter) override;
};