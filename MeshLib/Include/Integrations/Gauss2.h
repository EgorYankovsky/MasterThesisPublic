#pragma once
#include "MeshImport.h"
#include "../Interfaces/INumericalIntegration.h"

class MESHES_API Gauss2 final : public INumericalIntegration {
private:

	std::array<double_t, 2> _t = { 0.577'350'2692,
							      -0.577'350'2692 };

	std::array<double_t, 2> _tau = { 1.0,
								     1.0 };
public:
	Gauss2() {}
	~Gauss2() {}
	auto Integrate(const function&) -> double_t override;
};