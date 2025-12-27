#include "pch.h"
#include "..\..\Include\FiniteMethods\VectorFEM.h"

void VectorFEM::solve_parabolic() {
}

void VectorFEM::solve_elliptical()
{
}

auto VectorFEM::generate_matrix() -> SparseMatrix
{
    return SparseMatrix();
}

auto VectorFEM::generate_vector() -> Vector
{
    return Vector();
}

void VectorFEM::solve() {
}

void VectorFEM::commit_boundary_conditions(SparseMatrix& M, Vector& v, const double_t& t) {
}