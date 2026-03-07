#pragma once

#include <array>
#include <functional>

#include "MeshImport.h"

class MESHES_API JacobiMatrix {
private:

    // Points arrays.
    static std::array<double_t, 8> _x;
    static std::array<double_t, 8> _y;
    static std::array<double_t, 8> _z;

    // Template functions.
    //static inline double const W_(double t) { return 0.5 * (1.0 - t); }
    //static inline double const W(double t)  { return 0.5 * (1.0 + t); }
    static inline auto W_(const double_t& t) -> const double_t { return 1.0 - t; };
    static inline auto  W(const double_t& t) -> const double_t { return 1.0 + t; };

    // Local derivatives. 
    /*
    static inline double dxde(double eps, double eta, double zeta);
    static inline double dyde(double eps, double eta, double zeta);
    static inline double dzde(double eps, double eta, double zeta);

    static inline double dxdn(double eps, double eta, double zeta);
    static inline double dydn(double eps, double eta, double zeta);
    static inline double dzdn(double eps, double eta, double zeta);

    static inline double dxdc(double eps, double eta, double zeta);
    static inline double dydc(double eps, double eta, double zeta);
    static inline double dzdc(double eps, double eta, double zeta);
    */

public:

    JacobiMatrix() = delete;
    static void SetValues(const std::array<double_t, 8>& x
                        , const std::array<double_t, 8>& y
                        , const std::array<double_t, 8>& z);

    static inline auto dxde(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;
    static inline auto dyde(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;
    static inline auto dzde(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;

    static inline auto dxdn(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;
    static inline auto dydn(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;
    static inline auto dzdn(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;

    static inline auto dxdc(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;
    static inline auto dydc(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;
    static inline auto dzdc(const double_t& eps, const double_t& eta, const double_t& zeta) -> double_t;

    //static std::function<double(double, double, double)> const GetValueAt(size_t i, size_t j);
    //static std::function<double(double, double, double)> const GetValueAtInverse(size_t i, size_t j);
    //static std::function<double(double, double, double)> const GetValueAtInverseNoDet(size_t i, size_t j);
    //static std::function<double(double, double, double)> const GetValueAtTransposed(size_t i, size_t j);
    //static std::function<double(double, double, double)> const GetDeterminant();

    static auto GetValueAt(const size_t& i, const size_t& j)             -> std::function<double_t(double_t, double_t, double_t)>;
    static auto GetValueAtInverse(const size_t& i, const size_t& j)      -> std::function<double_t(double_t, double_t, double_t)>;
    static auto GetValueAtInverseNoDet(const size_t& i, const size_t& j) -> std::function<double_t(double_t, double_t, double_t)>;
    static auto GetValueAtTransposed(const size_t& i, const size_t& j)   -> std::function<double_t(double_t, double_t, double_t)>;
    static auto GetDeterminant()                                         -> std::function<double_t(double_t, double_t, double_t)>;
};