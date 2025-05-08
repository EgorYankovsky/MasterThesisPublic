#pragma once

#include <vector>
#include <array>

#include "LocalVector.h"

class GlobalVector
{
private:
    std::vector<double> _values{};
    void add_local_vector_values(const std::array<size_t, 12> localRibs, const LocalVector& b);

public:
    size_t get_size() const { return _values.size(); }

    inline double operator() (size_t i) const { return i < get_size() ? _values[i] : throw "Index run out of Vector range."; };
    double& operator() (size_t i);

    GlobalVector();
    GlobalVector(size_t size) { _values.resize(size); };
    ~GlobalVector() {}

    void fill(std::vector<std::array<size_t, 13>> areas, std::vector<std::array<double, 3>> points,
        std::vector<std::pair<size_t, size_t>> generatedRibs);
    void commit_boundary_conditions(std::vector<std::array<size_t, 6>> borderRibs, std::vector<std::array<double, 3>> points, std::vector<std::pair<size_t, size_t>> generatedRibs);

    double norma() const;

    friend double operator* (const GlobalVector v1, const GlobalVector v2);
    friend GlobalVector operator* (const double a, const GlobalVector v);
    friend GlobalVector operator+ (const GlobalVector v1, const GlobalVector v2);
    friend GlobalVector operator- (const GlobalVector v1, const GlobalVector v2);
};