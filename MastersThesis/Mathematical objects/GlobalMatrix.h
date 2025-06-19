#pragma once

#include <vector>
#include <array>
#include <algorithm>

#include "..\Logger\FileLogger.h"
//#include "LocalMatrix.h"
#include "GlobalVector.h"

#include "3dim/LocalMatrixG3D.h"
#include "3dim/LocalMatrixM3D.h"
#include "3dim/LocalVector3D.h"

#include "2dim/LocalMatrixG2D.h"
#include "2dim/LocalMatrixM2D.h"
#include "2dim/LocalMatrixMrr2D.h"
#include "2dim/LocalVector2D.h"

class GlobalMatrix {
private:
    size_t _size = 0;

    bool _is_portrait_generated = false;
    inline bool is_portrait_generated() const { return _is_portrait_generated; }
    
    void add_local_matrix_values(const LocalElement& element, const ILocalMatrix& M);
    void add_local_matrix_values(const std::array<size_t, 12>& element, const ILocalMatrix& M);

    //void add_local_matrixG_values(const LocalElement& element, const LocalMatrixG2D& M);
    //void add_local_matrixM_values(const LocalElement& element, const LocalMatrixM2D& M);
    //void add_local_matrixMrr_values(const LocalElement& element, const LocalMatrixMrr2D& M);
    //void add_local_matrixG_values(const std::array<size_t, 12>& element, const LocalMatrixG3D& M);
    //void add_local_matrixM_values(const std::array<size_t, 12>& element, const LocalMatrixM3D& M);

    double_t get_al_value(size_t i, size_t j) const;
    double_t get_au_value(size_t i, size_t j) const;
    
public:
    inline size_t get_size() const noexcept { return _di.size(); }

    void generate_portrait(const std::vector<LocalElement>& elements, size_t points_amount) noexcept;
    void generate_portrait(const std::vector<LocalElementVector>& elements, size_t ribs_amount) noexcept;

    //void fillG(std::vector<LocalElement>* elements, std::vector<Point2D>* points);
    //void fillM(std::vector<LocalElement>* elements, std::vector<Point2D>* points);
    //void fillMrr(std::vector<LocalElement>* elements, std::vector<Point2D>* points);
    
    void fillG(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points);
    void fillM(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points);
    void fillMrr(const std::vector<LocalElement>& elements, const std::vector<Point2D>& points);

    // Fill G and M with pointers in ribs.
    void fillG(const std::vector<LocalElementVector>& elements, const std::vector<Rib>& ribs);
    void fillM(const std::vector<LocalElementVector>& elements, const std::vector<Rib>& ribs);

    // Fill G and M with integer indexes in ribs.
    void fillG(const std::vector<LocalElementVector>& elements, const std::vector<Point3D>& points, const std::vector<Rib>& ribs);
    void fillM(const std::vector<LocalElementVector>& elements, const std::vector<Point3D>& points, const std::vector<Rib>& ribs);


    inline void copy_portrait(const GlobalMatrix& M) {
        this->_ig = M._ig;
        this->_jg = M._jg;
        this->_di.resize(M._di.size());
        this->_al.resize(M._al.size());
        this->_au.resize(M._au.size());
        _is_portrait_generated = true;
    };

    std::vector<double_t> _al{};
    std::vector<double_t> _au{};
    std::vector<double_t> _di{};

    std::vector<size_t> _ig{};
    std::vector<size_t> _jg{};

    void copy(const GlobalMatrix& m);

    inline double_t al(size_t i) const { return i < _al.size() ? _al[i] : throw "_al argument out of range."; }
    inline double_t au(size_t i) const { return i < _au.size() ? _au[i] : throw "_au argument out of range."; }
    inline double_t di(size_t i) const { return i < _di.size() ? _di[i] : throw "_di argument out of range."; }

    inline size_t ig(size_t i) const { return i < _ig.size() ? _ig[i] : throw "_ig argument out of range."; }
    inline size_t jg(size_t i) const { return i < _jg.size() ? _jg[i] : throw "_jg argument out of range."; }
    
    double_t get_value(size_t i, size_t j);

    double_t operator() (size_t i, size_t j) const;   // getter.
    //double_t& operator() (size_t i, size_t j);      // setter.

    GlobalMatrix() {};
    GlobalMatrix(std::vector<double_t> al, std::vector<double_t> au, std::vector<double_t> di,
        std::vector<size_t> ig, std::vector<size_t> jg) : _al(al), _au(au), _di(di), _ig(ig), _jg(jg) {};
    ~GlobalMatrix() {};

    friend GlobalVector operator*(const GlobalMatrix A, const GlobalVector b);
    friend GlobalMatrix operator*(double_t c, const GlobalMatrix A);
    friend GlobalMatrix operator+(GlobalMatrix M1, GlobalMatrix M2);
    friend GlobalMatrix operator-(GlobalMatrix M1, GlobalMatrix M2);
};