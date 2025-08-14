#pragma once

#include <cmath>

struct IPoint {};

struct Point2D : public IPoint {
    Point2D() {};
    Point2D(double_t _r, double_t _z) : r(_r), z(_z) {};
    double_t r = 0.0;
    double_t z = 0.0;
};

struct Point3D : public IPoint {
    Point3D() {};
    Point3D(double_t _x, double_t _y, double_t _z) :
        x(_x), y(_y), z(_z) {}; 
    double_t x = 0.0;
    double_t y = 0.0;
    double_t z = 0.0;
};

struct Rib {
    size_t first_point_index;
    size_t second_point_index;
    
    double_t get_length_2D() {

    }

    double_t get_length_3D() {

    }
};

struct IBorder {};

struct Border2D : public IBorder{};

struct Border3D : public IBorder{};