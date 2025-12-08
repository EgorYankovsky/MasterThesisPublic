#pragma once

#include "Vector.h"

class SparseMatrix final {
private:
    size_t _size = 0;
    bool _is_portrait_generated = false;

    std::vector<double_t> _al{};
    std::vector<double_t> _au{};
    std::vector<double_t> _di{};

    std::vector<size_t> _ig{};
    std::vector<size_t> _jg{};

    auto get_al_value(size_t i, size_t j) const noexcept -> double_t;
    auto get_au_value(size_t i, size_t j) const noexcept -> double_t;

public:
    SparseMatrix() :
        _al({}), _au({}), _di({}), _ig({}), _jg({}) { };
    SparseMatrix(const std::vector<double_t>& al, 
                 const std::vector<double_t>& au, 
                 const std::vector<double_t>& di,
                 const std::vector<size_t>& ig, 
                 const std::vector<size_t>& jg) : 
                 _al(al), _au(au), _di(di), _ig(ig), _jg(jg) { };
    ~SparseMatrix() {};


    inline auto is_portrait_generated() const -> bool { return _is_portrait_generated; }
    inline auto get_size() const noexcept -> size_t { return _di.size(); }

    void generate_portrait(const std::vector<size_t>& elements, const size_t& items_amount);

    inline void copy_portrait(const SparseMatrix& M) {
        this->_ig = M._ig;
        this->_jg = M._jg;
        this->_di.resize(M._di.size());
        this->_al.resize(M._al.size());
        this->_au.resize(M._au.size());
        _is_portrait_generated = true;
    };

    void copy(const SparseMatrix& M) {
        this->_ig = M._ig;
        this->_jg = M._jg;
        this->_di = M._di;
        this->_al = M._al;
        this->_au = M._au;
        _is_portrait_generated = true;
    }

    inline auto al(size_t i) const -> double_t { return i < _al.size() ? _al[i] : throw "_al argument out of range."; }
    inline auto au(size_t i) const -> double_t { return i < _au.size() ? _au[i] : throw "_au argument out of range."; }
    inline auto di(size_t i) const -> double_t { return i < _di.size() ? _di[i] : throw "_di argument out of range."; }

    inline auto ig(size_t i) const -> size_t { return i < _ig.size() ? _ig[i] : throw "_ig argument out of range."; }
    inline auto jg(size_t i) const -> size_t { return i < _jg.size() ? _jg[i] : throw "_jg argument out of range."; }

    auto get_value(size_t i, size_t j) const -> double_t;
    double_t& set_value(size_t i, size_t j, double_t value);

    auto operator() (size_t i, size_t j) const -> double_t { return get_value(i, j); };          // getter.
    double_t& operator() (size_t i, size_t j, double_t value) { return set_value(i, j, value); } // setter.

    friend Vector operator*(const SparseMatrix& A, const Vector& b);
    friend SparseMatrix operator*(double_t c, const SparseMatrix& A);
    friend SparseMatrix operator+(const SparseMatrix& M1, const SparseMatrix& M2);
    friend SparseMatrix operator-(const SparseMatrix& M1, const SparseMatrix& M2);
};