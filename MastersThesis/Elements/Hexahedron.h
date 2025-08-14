#pragma once

#include "IElement.h"

class Hexahedron : public IElement {
public:
    Hexahedron() {}
    ~Hexahedron() {}

    DenseMatrix generate_stiffness_matrix() override;
};