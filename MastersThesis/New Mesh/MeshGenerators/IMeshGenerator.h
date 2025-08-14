#pragma once

#include <vector>

#include "..\..\SpatialPrimitives.h"
#include "..\..\Elements\IElement.h"

class IMeshGenerator {
public:
    virtual std::vector<IPoint> generate_points() = 0;
    virtual std::vector<IPoint> generate_points_hex() = 0;
    virtual std::vector<Rib> generate_ribs() = 0;
    virtual std::vector<IBorder> generate_borders() = 0;
    virtual std::vector<IElement> generate_elements() = 0;
    virtual ~IMeshGenerator() {}
};