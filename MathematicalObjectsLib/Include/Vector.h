#pragma once

#include <vector>
#include <cmath>

class Vector final {
private:
    std::vector<double_t> _values{};
public:

    static auto create(const std::vector<double_t>&) -> Vector;

    Vector() : _values({}) { }
    Vector(size_t size) { _values.resize(size); };
    Vector(const std::vector<double_t>& p, const std::vector<double_t>& g); // ???
    Vector(double* x, int nb) { for (int i(0); i < nb; ++i) _values.push_back(x[i]); }
    ~Vector() {};

    inline auto get_at(size_t i) const -> double_t { return i < get_size() ? _values[i] : throw std::exception("Index out of range."); }
    inline void set_at(size_t i, const double_t& value) { if (i >= get_size()) throw std::exception("Index out of range."); _values[i] = value; }

    inline auto operator()(size_t i) const -> double_t { return i < get_size() ? _values[i] : throw std::exception("Index out of range."); }
    inline double_t& operator()(size_t i) { if (i < get_size()) return _values[i]; throw std::exception("Index out of range."); }
    inline auto get_size() const -> size_t { return _values.size(); }

    auto norma() const -> double_t;

    inline void copy(Vector* v) { 
        for (size_t i(0); i < v->get_size(); ++i) {
            if (i < get_size()) _values[i] = v->get_at(i);
            else _values.push_back(v->get_at(i));
        }
    }

    inline void copy(const Vector& v) { 
        for (size_t i(0); i < v.get_size(); ++i) {
            if (i < get_size()) _values[i] = v(i);
            else _values.push_back(v(i));
        }
    }
    
    friend auto operator+(const Vector&, const Vector&) -> Vector;
    friend auto operator-(const Vector&, const Vector&) -> Vector;
    friend auto operator*(const Vector&, const Vector&) -> double_t;
    friend auto operator*(const double_t, const Vector&) -> Vector;

    friend inline void commit_boundary_condition(Vector& v, const double_t& func_v, const size_t& index) { 
        //v._values[index] += func_v*10e20; 
        v._values[index] = func_v; 
    }

    // It was at this moment he knew, He f*cked up
    friend void operator<<(Vector&, std::pair<const Vector&, const std::vector<size_t>&>);
};