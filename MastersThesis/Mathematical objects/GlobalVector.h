#pragma once

#include <vector>
#include <array>

#include "2dim/LocalVector2D.h"
#include "3dim/LocalVector3D.h"
//#include "../Functions/EMFunctions.h"

class GlobalVector {
private:
    std::vector<double> _values{};
    void add_local_vector_values(const LocalElement& local_element, const LocalVector2D& local_vector);
    void add_local_vector_values(std::array<size_t, 12> local_element, const LocalVector3D& local_vector);
    void add_local_vector_values(double_t sigma, std::array<size_t, 12> local_element, const LocalVector3D& local_vector);

public:
    size_t get_size() const { return _values.size(); }

    inline double_t operator() (size_t i) const { return i < get_size() ? _values[i] : throw "Index run out of Vector range."; };
    inline double_t& operator() (size_t i) { return _values[i]; };

    GlobalVector() {};
    GlobalVector(size_t size) { _values.resize(size); };
    GlobalVector(std::vector<double> values) : _values(values) {};
    GlobalVector(double* values, int size);
    ~GlobalVector() {}

    void fill(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points, double_t time);
    void fill(const std::vector<LocalElementVector>& elements, const std::vector<Rib>& ribs, double_t time);
    void fill(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points, double_t time, 
              double_t induction_loop_radius, double_t electric_current_density);
    void fill(const std::vector<LocalElementVector>& elements, const std::vector<Point3D>& points, const std::vector<Rib>& ribs, 
              double_t time);
    void fill(const std::vector<LocalElementVector>& elements, const std::vector<Point3D>& points, const std::vector<Rib>& ribs,
              size_t time);

    inline void copy(const GlobalVector& v) { _values = v._values; }

    double_t norma() const;

    friend double_t operator* (const GlobalVector v1, const GlobalVector v2);
    friend GlobalVector operator* (const double_t a, const GlobalVector v);
    friend GlobalVector operator+ (const GlobalVector v1, const GlobalVector v2);
    friend GlobalVector operator- (const GlobalVector v1, const GlobalVector v2);

    friend class FEM2D;
};