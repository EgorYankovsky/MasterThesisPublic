#pragma once

#include <cmath>
#include <vector>
#include <array>
#include <memory>
#include <MeshHeader.h>

#include "NumericalSolversImport.h"

namespace BasisFunctions {

	auto w(const double& tau) -> double;
	auto w_(const double& tau) -> double;

	auto NUMERICAL_SOLVERS_API q4(const std::vector<double>&
								, const std::vector<std::shared_ptr<IPoint>>&
								, const double&
								, const double&) -> double;
	
	auto NUMERICAL_SOLVERS_API q12(const std::vector<double>&
								 , const std::vector<std::shared_ptr<IPoint>>&
								 , const double&
								 , const double&
								 , const double&) -> std::array<double, 3>;

	auto NUMERICAL_SOLVERS_API q12h(const std::vector<double>&
								  , const std::vector<std::shared_ptr<IPoint>>&
								  , const double&
								  , const double&
								  , const double&) -> std::array<double, 3>;
}