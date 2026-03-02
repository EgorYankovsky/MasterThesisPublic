#pragma once
#include "MeshImport.h"

#include "../Interfaces/INumericalIntegration.h"

class MESHES_API Gauss3 final : public INumericalIntegration {
private:

    std::array<double_t, 3> _t { 0.0,
                                 0.774'596'669'24,
                                -0.774'596'669'24 };

    std::array<double_t, 3> _tau { 8.0 / 9.0,
                                   5.0 / 9.0,
                                   5.0 / 9.0 };
public:
    Gauss3() {}
    ~Gauss3() {}
	auto Integrate(const function&) -> double_t override;
};