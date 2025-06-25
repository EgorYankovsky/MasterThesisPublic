#pragma once

#include <vector>
#include "..\Tasks\DirectTask.h"
#include "..\ParametersHeader.h"
#include "..\Mesh\Meshes\TimeMesh.h"

class Vector {
private:
    std::vector<double_t> _values{};
public:
    Vector(size_t size) { _values.resize(size); };
    ~Vector() {};

    inline double_t operator()(size_t i) const { return _values[i]; }
    inline double_t& operator()(size_t i) { return _values[i]; }
    inline size_t get_size() const { return _values.size(); }

    void fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> first, 
              std::shared_ptr<DirectTask> current, const Vector& deltB);
};
