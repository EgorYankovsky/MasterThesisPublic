#pragma once

#include "MeshGenerators\\Generators.h"

class Mesh {
private:
    std::vector<IPoint> _points{};
    std::vector<Rib> _ribs{};
    std::vector<IBorder> _borders{};
    std::vector<IElement> _elements{};
    IMeshGenerator* _mesh_generator;
public:
    Mesh(IMeshGenerator* mesh_generator) {
        _mesh_generator = mesh_generator;
    }
    ~Mesh() {}
};