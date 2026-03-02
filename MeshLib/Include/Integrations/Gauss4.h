#pragma once
#include "MeshImport.h"

#include "../Interfaces/INumericalIntegration.h"

class MESHES_API Gauss4 final : public INumericalIntegration {
private:

    std::array<double_t, 4> _t { -0.861'136'311'6,
                                 -0.339'981'043'6,
                                  0.339'981'043'6,
                                  0.861'136'311'6 };

    std::array<double_t, 4> _tau { 0.347'854'845'1,
                                   0.652'145'154'9,
                                   0.652'145'154'9,
                                   0.347'854'845'1 };
public:
    Gauss4() {}
    ~Gauss4() {}
    auto Integrate(const function&) -> double_t override;
};