#pragma once

#include "IMeshGenerator.h"

class CylindricalMeshGenerator : public IMeshGenerator {
public:
    CylindricalMeshGenerator() {}
    ~CylindricalMeshGenerator() {}
    std::vector<IPoint> generate_points() override;
    std::vector<Rib> generate_ribs() override;
    std::vector<IBorder> generate_borders() override;
    std::vector<IElement> generate_elements() override;
};