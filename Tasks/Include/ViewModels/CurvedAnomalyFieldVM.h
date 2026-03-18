#pragma once

#include <vector>
#include <array>

#include "TasksImport.h"

/*
* [0] =>
*       [0] -> x0
*       [1] -> x1
*       [2] -> y0
*       [3] -> y1
*       [4] -> z0
*       [5] -> z1
* [1] -> mu
* [2] -> gamma
* [3] -> sigma
*/
//using area3D = std::tuple<std::array<size_t, 6>, double, double, double>;

/*
* [0] -> border type
* [1] -> formula num
* [2] -> px0
* [3] -> pxk
* [4] -> py0
* [5] -> pyk
* [6] -> pz0
* [7] -> pzk
*/
using border3D = std::array<size_t, 8>;

/*
* [0] -> x
* [1] -> y
* [2] -> z
*/
using point = std::array<double, 3>;

class TASKS_API CurvedAnomalyFieldVM {
private:
    size_t _lines_x;
    size_t _lines_y;
    size_t _lines_z;

    // points stored in row-major order: x changes fastest, then y, then z
    std::vector<point> _points;

    std::vector<std::pair<size_t, double>> _delims_x;
    std::vector<std::pair<size_t, double>> _delims_y;
    std::vector<std::pair<size_t, double>> _delims_z;

    size_t _areas_amount;
    std::vector<std::tuple<std::array<size_t, 6>, double, double, double>> _areas;

    size_t _borders_amount;
    std::vector<border3D> _borders;

    CurvedAnomalyFieldVM(size_t lines_x, size_t lines_y, size_t lines_z,
                         const std::vector<std::array<double, 3>>& points,
                         const std::vector<std::pair<size_t, double>>& delims_x,
                         const std::vector<std::pair<size_t, double>>& delims_y,
                         const std::vector<std::pair<size_t, double>>& delims_z,
                         const size_t& areas_amount, const std::vector<std::tuple<std::array<size_t, 6>, double, double, double>>& areas,
                         const size_t& borders_amount, const std::vector<border3D>& borders) :
        _lines_x(lines_x), _lines_y(lines_y), _lines_z(lines_z), _points(points),
        _delims_x(delims_x), _delims_y(delims_y), _delims_z(delims_z),
        _areas_amount(areas_amount), _areas(areas), _borders_amount(borders_amount), _borders(borders) {}

public:
    ~CurvedAnomalyFieldVM() {};
    static auto create(size_t lines_x, size_t lines_y, size_t lines_z,
                       const std::vector<std::array<double, 3>>& points,
                       const std::vector<std::pair<size_t, double>>& delims_x,
                       const std::vector<std::pair<size_t, double>>& delims_y,
                       const std::vector<std::pair<size_t, double>>& delims_z,
                       const size_t& areas_amount, const std::vector<std::tuple<std::array<size_t, 6>, double, double, double>>& areas,
                       const size_t& borders_amount, const std::vector<border3D>& borders) -> CurvedAnomalyFieldVM;

    inline auto lines_x() const noexcept -> size_t { return _lines_x; }
    inline auto lines_y() const noexcept -> size_t { return _lines_y; }
    inline auto lines_z() const noexcept -> size_t { return _lines_z; }

    inline auto points() const noexcept -> std::vector<std::array<double, 3>> { return _points; }

    inline auto delims_x() const noexcept -> std::vector<std::pair<size_t, double>> { return _delims_x; }
    inline auto delims_y() const noexcept -> std::vector<std::pair<size_t, double>> { return _delims_y; }
    inline auto delims_z() const noexcept -> std::vector<std::pair<size_t, double>> { return _delims_z; }

    inline auto areas_amount() const noexcept -> size_t { return _areas_amount; }
    inline auto areas() const noexcept -> std::vector<std::tuple<std::array<size_t, 6>, double, double, double>> { return _areas; }

    inline auto borders_amount() const noexcept -> size_t { return _borders_amount; }
    inline auto borders() const noexcept -> std::vector<border3D> { return _borders; }
};

