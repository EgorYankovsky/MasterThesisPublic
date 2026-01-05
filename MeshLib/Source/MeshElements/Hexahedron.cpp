#include "pch.h"
#include "Include/MeshElements/Hexahedron.h"

auto 
MeshElements::Hexahedron::generate_stiffness_matrix(const std::vector<std::shared_ptr<IPoint>>&points) -> DenseMatrix {
	throw std::exception("Hexahedron::generate_stiffness_matrix not implemented.");
}

auto 
MeshElements::Hexahedron::generate_mass_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	throw std::exception("Hexahedron::generate_mass_matrix not implemented.");
}

auto 
MeshElements::Hexahedron::generate_potential_matrix(const std::vector<std::shared_ptr<IPoint>>& points) -> DenseMatrix {
	throw std::exception("Hexahedron::generate_potential_matrix not implemented.");
}

auto 
MeshElements::Hexahedron::generate_C_matrix(const std::vector<std::shared_ptr<IPoint>>&) -> DenseMatrix {
	throw std::exception("Hexahedron::generate_C_matrix not implemented.");
}

auto 
MeshElements::Hexahedron::generate_vector(const std::vector<std::shared_ptr<IPoint>>& points
						  , double_t  t
						  , std::variant<function2D, function3D>) -> Vector {
	throw std::exception("Hexahedron::generate_vector not implemented.");
}