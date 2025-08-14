#pragma once

#include "IElement.h"

class Parallelepiped : public IElement{ 
public:
    Parallelepiped() {}
    ~Parallelepiped() {}

    DenseMatrix generate_stiffness_matrix() override;
};