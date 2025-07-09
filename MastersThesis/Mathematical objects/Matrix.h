#pragma once

#include <vector>

#include "..\ParametersHeader.h"
#include "..\Mesh\Meshes\TimeMesh.h"
#include "..\Tasks\DirectTask.h"
#include "Vector.h"

class Matrix {
private:
    std::vector<std::vector<double_t>> _values{};
public:
    Matrix(size_t size) { _values.resize(size); for (auto& row : _values) row.resize(size); };
    ~Matrix() {};

    inline double_t operator()(size_t i, size_t j) const { return _values[i][j]; }
    inline double_t& operator()(size_t i, size_t j) { return _values[i][j]; }
    inline size_t get_size() const { return _values.size(); }

    double_t get_at(size_t i, size_t j) const { return _values[i][j]; }
    void set_at(size_t i, size_t j, double_t value) { _values[i][j] = value; }


    [[deprecated]] void fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> current, const Vector& deltB);
    void fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> current,
              const Vector& solution, const Vector& prev_solution);
};
