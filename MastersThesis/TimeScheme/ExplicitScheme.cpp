#include "ExplicitScheme.h"

void ExplicitScheme::basis_1(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
}

void ExplicitScheme::basis_2(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
}

void ExplicitScheme::basis_3(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
}

void ExplicitScheme::apply(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                           CylindricalMesh* mesh, TimeMesh* time_mesh, 
                           std::vector<GlobalVector>* solutions, size_t& time_iter) {
}
