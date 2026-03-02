#pragma once
#include "MeshImport.h"

#include "../Interfaces/INumericalIntegration.h"

class MESHES_API Gauss5 final : public INumericalIntegration {
private:

    std::array<double_t, 5> _t { -0.906'179'845'9,
                                 -0.538'469'310'1,
                                  0.0,
                                  0.538'469'310'1,
                                  0.906'179'845'9 };

    std::array<double_t, 5> _tau { 0.236'926'885'1,
                                   0.478'628'670'5,
                                   0.568'888'888'9,
                                   0.478'628'670'5,
                                   0.236'926'885'1 };
public:
    Gauss5() {}
    ~Gauss5() {}
    auto Integrate(const function&) -> double_t override;
};