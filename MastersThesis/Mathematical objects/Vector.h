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
    Vector(const std::vector<double_t>& p, const std::vector<double_t>& g);
    ~Vector() {};

    inline double_t get_at(size_t i) { return _values[i]; }
    inline void set_at(size_t i, double_t value) { _values[i] = value; }

    inline double_t operator()(size_t i) const { return _values[i]; }
    inline double_t& operator()(size_t i) { return _values[i]; }
    inline size_t get_size() const { return _values.size(); }

    [[deprecated]] void fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> first, 
              std::shared_ptr<DirectTask> current, const Vector& deltB);

    void fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> current, std::shared_ptr<DirectTask> previous,
              const Vector& solution, const Vector& prev_solution);

    inline void copy(Vector* v) { for (size_t i(0); i < v->get_size(); ++i) _values[i] = v->get_at(i); }
    void add(Vector* v);
};