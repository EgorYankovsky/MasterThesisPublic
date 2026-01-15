#pragma once

#include <cmath>
#include <vector>
#include <array>
#include <memory>
#include <MeshHeader.h>

#include "NumericalSolversImport.h"

namespace BasisFunctions {

	auto w(const double_t& tau) -> double_t;
	auto w_(const double_t& tau) -> double_t;

	auto NUMERICAL_SOLVERS_API q4(const std::vector<double_t>&
								, const std::vector<std::shared_ptr<IPoint>>&
								, const double_t&
								, const double_t&) -> double_t;
	
	auto NUMERICAL_SOLVERS_API q12(const std::vector<double_t>&
								 , const std::vector<std::shared_ptr<IPoint>>&
								 , const double_t&
								 , const double_t&
								 , const double_t&) -> std::array<double_t, 3>;
}