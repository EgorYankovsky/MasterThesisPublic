#pragma once

#include "pch.h"

class Vector final {
private:
    std::vector<double_t> _values{};
public:
    Vector() : _values({}) { }
    Vector(size_t size) { _values.resize(size); };
    Vector(const std::vector<double_t>& p, const std::vector<double_t>& g); // ???
    Vector(double* x, int nb) { for (int i(0); i < nb; ++i) _values.push_back(x[i]); }
    ~Vector() {};

    inline auto get_at(size_t i) const -> double_t { return _values[i]; }
    inline void set_at(size_t i, const double_t& value) { _values[i] = value; }

    inline auto operator()(size_t i) const -> double_t { return _values[i]; }
    inline double_t& operator()(size_t i) { return _values[i]; }
    inline auto get_size() const -> size_t { return _values.size(); }

    auto norma() const -> double_t;

    //[[deprecated]] void fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> first,
    //    std::shared_ptr<DirectTask> current, const Vector& deltB);

    //void fill(std::shared_ptr<DirectTask> synthetic, std::shared_ptr<DirectTask> current, std::shared_ptr<DirectTask> previous,
    //    const Vector& solution, const Vector& prev_solution);

    inline void copy(Vector* v) { for (size_t i(0); i < v->get_size(); ++i) _values[i] = v->get_at(i); }
    inline void copy(const Vector& v) { for (size_t i(0); i < v.get_size(); ++i) _values[i] = v.get_at(i); }
    
    friend auto operator+(const Vector&, const Vector&) -> Vector;
    friend auto operator-(const Vector&, const Vector&) -> Vector;
    friend auto operator*(const Vector&, const Vector&) -> double_t;
};