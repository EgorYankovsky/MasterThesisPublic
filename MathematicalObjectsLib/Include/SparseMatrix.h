#pragma once
#include "Vector.h"
#include "DenseMatrix.h"
#include <vector>

class SparseMatrix final {
private:
    size_t _size;
    bool _is_portrait_generated;

    std::vector<double_t> _al{};
    std::vector<double_t> _au{};
    std::vector<double_t> _di{};

    std::vector<size_t> _ig{};
    std::vector<size_t> _jg{};

    auto get_al_value(size_t i, size_t j) const noexcept -> double_t;
    auto get_au_value(size_t i, size_t j) const noexcept -> double_t;

    void set_al_value(size_t i, size_t j, double_t v);
    void set_au_value(size_t i, size_t j, double_t v);

public:

    static auto create(const std::vector<double_t>& al,
                       const std::vector<double_t>& au,
                       const std::vector<double_t>& di,
                       const std::vector<size_t>& ig,
                       const std::vector<size_t>& jg) -> SparseMatrix;

    SparseMatrix() :
        _al({}), _au({}), _di({}), _ig({}), _jg({}), 
        _size(0), _is_portrait_generated(false) { };

    // Better to use fabric as pattern.
    SparseMatrix(const std::vector<double_t>& al,
        const std::vector<double_t>& au,
        const std::vector<double_t>& di,
        const std::vector<size_t>& ig,
        const std::vector<size_t>& jg) :
        _al(al), _au(au), _di(di), _ig(ig), _jg(jg), _size(di.size()) {
        _is_portrait_generated = check_portrait();
    };

    ~SparseMatrix() {};


    inline auto is_portrait_generated() const -> bool { return _is_portrait_generated; }
    inline auto get_size() const noexcept -> size_t { return _di.size(); }

    inline auto check_portrait() const -> bool {
        return _ig.size() * _jg.size() *
               _au.size() * _al.size() * _di.size() > 0 &&
               *(_ig.end() - 1) == _jg.size() &&
               _jg.size() == _al.size() &&
               _al.size() == _au.size();
    }

    /// <summary>
    /// Method, that generates portrait.
    /// </summary>
    /// <param name="elements">List of elements with binded points or ribs.</param>
    /// <param name="items_amount">Points or ribs amount</param>
    void generate_portrait(const std::vector<std::vector<size_t>>& elements, const size_t& items_amount);

    inline void copy_portrait(const SparseMatrix& M) {
        this->_ig.resize(M._ig.size()); std::copy(M._ig.begin(), M._ig.end(), this->_ig.begin());
        this->_jg.resize(M._jg.size()); std::copy(M._jg.begin(), M._jg.end(), this->_jg.begin());
        this->_di.resize(M._di.size());
        this->_al.resize(M._al.size());
        this->_au.resize(M._au.size());
        _is_portrait_generated = true;
        _size = M._size;
    };

    void copy(const SparseMatrix& M) {
        this->_ig.resize(M._ig.size()); std::copy(M._ig.begin(), M._ig.end(), this->_ig.begin());
        this->_jg.resize(M._jg.size()); std::copy(M._jg.begin(), M._jg.end(), this->_jg.begin());
        this->_di.resize(M._di.size()); std::copy(M._di.begin(), M._di.end(), this->_di.begin());
        this->_al.resize(M._al.size()); std::copy(M._al.begin(), M._al.end(), this->_al.begin());
        this->_au.resize(M._au.size()); std::copy(M._au.begin(), M._au.end(), this->_au.begin());
        _is_portrait_generated = true;
        _size = M._size;
    }

    inline auto al(size_t i) const -> double_t { return i < _al.size() ? _al[i] : throw std::exception("_al argument out of range."); }
    inline auto au(size_t i) const -> double_t { return i < _au.size() ? _au[i] : throw std::exception("_au argument out of range."); }
    inline auto di(size_t i) const -> double_t { return i < _di.size() ? _di[i] : throw std::exception("_di argument out of range."); }

    inline auto ig(size_t i) const -> size_t { return i < _ig.size() ? _ig[i] : throw std::exception("_ig argument out of range."); }
    inline auto jg(size_t i) const -> size_t { return i < _jg.size() ? _jg[i] : throw std::exception("_jg argument out of range."); }

    auto get_value(size_t i, size_t j) const -> double_t;
    void set_value(size_t i, size_t j, double_t value);

    auto operator() (size_t i, size_t j) const -> double_t { return get_value(i, j); };          // getter.
    //double_t& operator() (size_t i, size_t j); // setter.

    friend Vector operator*(const SparseMatrix& A, const Vector& b);
    friend SparseMatrix operator*(double_t c, const SparseMatrix& A);
    friend SparseMatrix operator+(const SparseMatrix& M1, const SparseMatrix& M2);
    friend SparseMatrix operator-(const SparseMatrix& M1, const SparseMatrix& M2);
    
    friend void symm(SparseMatrix& M, Vector& b, const size_t& index) {
        for (size_t i(0); i < M._ig.size() - 1; ++i)
            for (size_t j(0); j < M._ig[i + 1] - M._ig[i]; ++j) {
                if ((index == M._jg[M._ig[i] + j] || index == M._jg[M._ig[i] + j]) &&
                    M._al[M._ig[i] + j] != 0) {
                    auto k = -b(M._jg[M._ig[i] + j]) * M._al[M._ig[i] + j];
                    b(i) += k;
                    M._al[M._ig[i] + j] = 0;
                }
                if (index == i && M._au[M._ig[i] + j] != 0) {
                    auto k = -b(i) * M._au[M._ig[i] + j];
                    b(M._jg[M._ig[i] + j]) += k;
                    M._au[M._ig[i] + j] = 0;
                }
                //if ((index == i || index == i) && M._au[M._ig[i] + j] != 0) {
                //    auto k = -b(i) * M._au[M._ig[i] + j];
                //    b(M._jg[M._ig[i] + j]) += k;
                //    M._au[M._ig[i] + j] = 0;
                //}
            }
        
        
        //for (size_t i(0); i < m._ig.size() - 1; ++i)
        //    for (size_t j(0); j < m._ig[i + 1] - m._ig[i]; ++j) {
        //        if ((rib_number == m._jg[m._ig[i] + j] or rib_number == m._jg[m._ig[i] + j]) and
        //            m._al[m._ig[i] + j] != 0) {
        //            auto k = -v(m._jg[m._ig[i] + j]) * m._al[m._ig[i] + j];
        //            v(i) += k;
        //            m._al[m._ig[i] + j] = 0;
        //        }
        //        if ((rib_number == i or rib_number == i) and m._au[m._ig[i] + j] != 0) {
        //            auto k = -v(i) * m._au[m._ig[i] + j];
        //            v(m._jg[m._ig[i] + j]) += k;
        //            m._au[m._ig[i] + j] = 0;
        //        }
        //    }
    }

    friend inline void commit_boundary_condition(SparseMatrix& M, const size_t& index) { 
        //M._di[index] *= 10e20;
        for (size_t j(M._ig[index]); j < M._ig[index + 1]; ++j) M._al[j] = 0;
        M._di[index] = 1.0;
        for (size_t j = 0; j < M._jg.size(); ++j)
            if (M._jg[j] == index) M._au[j] = 0;
    }

    // It was at this moment he knew, He f*cked up
    friend void operator<<(SparseMatrix&, std::pair<const DenseMatrix&, const std::vector<size_t>&>);
};