#include "ImplicitScheme.h"


void ImplicitScheme::basis_1(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {

}

void ImplicitScheme::basis_2(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
}

void ImplicitScheme::basis_3(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                             CylindricalMesh* mesh, TimeMesh* time_mesh, 
                             std::vector<GlobalVector>* solutions, size_t& time_iter) {
}

void ImplicitScheme::apply(GlobalMatrix& A, GlobalMatrix M, GlobalVector& b, 
                           CylindricalMesh* mesh, TimeMesh* time_mesh, 
                           std::vector<GlobalVector>* solutions, size_t& time_iter) {
}
