#pragma once

#include <vector>
#include <array>
#include <algorithm>

#include "..\Logger\FileLogger.h"
#include "LocalMatrix.h"
#include "GlobalVector.h"


class GlobalMatrix {
private:
    size_t _size = 0;

    bool _is_portrait_generated = false;
    inline bool is_portrait_generated() const { return _is_portrait_generated; }

    void add_local_matrix_values(const std::array<size_t, 12> local_ribs, const LocalMatrix& G, const LocalMatrix& M);

    double_t get_al_value(size_t i, size_t j) const;
    double_t get_au_value(size_t i, size_t j) const;
    
public:
    inline size_t get_size() const { return _di.size(); }

    void generate_portrait(std::vector<LocalElement>* elements, size_t points_amount);
    
    void fill(std::vector<std::array<size_t, 13>> areas, std::vector<std::array<double_t, 3>> points,
        std::vector<std::pair<size_t, size_t>> generated_ribs, std::vector<std::pair<size_t, std::pair<double_t, double_t>>> areas_info);

    void commit_boundary_conditions(std::vector<std::array<size_t, 6>> border_ribs);

    std::vector<double_t> _al{};
    std::vector<double_t> _au{};
    std::vector<double_t> _di{};

    std::vector<size_t> _ig{};
    std::vector<size_t> _jg{};

    inline double_t al(size_t i) const { return i < _al.size() ? _al[i] : throw "_al argument out of range."; }
    inline double_t au(size_t i) const { return i < _au.size() ? _au[i] : throw "_au argument out of range."; }
    inline double_t di(size_t i) const { return i < _di.size() ? _di[i] : throw "_di argument out of range."; }

    inline size_t ig(size_t i) const { return i < _ig.size() ? _ig[i] : throw "_ig argument out of range."; }
    inline size_t jg(size_t i) const { return i < _jg.size() ? _jg[i] : throw "_jg argument out of range."; }
    
    double_t get_value(size_t i, size_t j);

    double_t operator() (size_t i, size_t j) const;   // getter.
    double_t& operator() (size_t i, size_t j);        // setter.

    GlobalMatrix();
    ~GlobalMatrix();

    friend GlobalVector operator*(const GlobalMatrix A, const GlobalVector b);
};