#pragma once

#include <array>
#include <functional>

#include "MeshImport.h"

class MESHES_API JacobiMatrix {
private:

    // Points arrays.
    std::array<double, 8> _x;
    std::array<double, 8> _y;
    std::array<double, 8> _z;

    // Template functions.
    static inline auto _W(const double& t) -> const double { return 1.0 - t; };
    static inline auto  W(const double& t) -> const double { return 1.0 + t; };

    std::function<double(double, double, double)> dxde = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eta) * _W(zeta) * (_x[1] - _x[0]) +
                         W(eta) * _W(zeta) * (_x[3] - _x[2]) +
                        _W(eta) *  W(zeta) * (_x[5] - _x[4]) +
                         W(eta) *  W(zeta) * (_x[7] - _x[6])); };
    
    std::function<double(double, double, double)> dyde = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eta) * _W(zeta) * (_y[1] - _y[0]) +
                         W(eta) * _W(zeta) * (_y[3] - _y[2]) +
                        _W(eta) *  W(zeta) * (_y[5] - _y[4]) +
                         W(eta) *  W(zeta) * (_y[7] - _y[6])); };

    std::function<double(double, double, double)> dzde = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eta) * _W(zeta) * (_z[1] - _z[0]) +
                         W(eta) * _W(zeta) * (_z[3] - _z[2]) +
                        _W(eta) *  W(zeta) * (_z[5] - _z[4]) +
                         W(eta) *  W(zeta) * (_z[7] - _z[6])); };
    
    std::function<double(double, double, double)> dxdn = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eps) * _W(zeta) * (_x[2] - _x[0]) +
                         W(eps) * _W(zeta) * (_x[3] - _x[1]) +
                        _W(eps) *  W(zeta) * (_x[6] - _x[4]) +
                         W(eps) *  W(zeta) * (_x[7] - _x[5])); };
    
    std::function<double(double, double, double)> dydn = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eps) * _W(zeta) * (_y[2] - _y[0]) +
                         W(eps) * _W(zeta) * (_y[3] - _y[1]) +
                        _W(eps) *  W(zeta) * (_y[6] - _y[4]) +
                         W(eps) *  W(zeta) * (_y[7] - _y[5])); };

    std::function<double(double, double, double)> dzdn = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eps) * _W(zeta) * (_z[2] - _z[0]) +
                         W(eps) * _W(zeta) * (_z[3] - _z[1]) +
                        _W(eps) *  W(zeta) * (_z[6] - _z[4]) +
                         W(eps) *  W(zeta) * (_z[7] - _z[5])); };

    std::function<double(double, double, double)> dxdc = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eps) * _W(eta) * (_x[4] - _x[0]) +
                         W(eps) * _W(eta) * (_x[5] - _x[1]) +
                        _W(eps) *  W(eta) * (_x[6] - _x[2]) +
                         W(eps) *  W(eta) * (_x[7] - _x[3])); };
    
    std::function<double(double, double, double)> dydc = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eps) * _W(eta) * (_y[4] - _y[0]) +
                         W(eps) * _W(eta) * (_y[5] - _y[1]) +
                        _W(eps) *  W(eta) * (_y[6] - _y[2]) +
                         W(eps) *  W(eta) * (_y[7] - _y[3])); };

    std::function<double(double, double, double)> dzdc = [this](const double& eps, const double& eta, const double& zeta) {
        return 0.125 * (_W(eps) * _W(eta) * (_z[4] - _z[0]) +
                         W(eps) * _W(eta) * (_z[5] - _z[1]) +
                        _W(eps) *  W(eta) * (_z[6] - _z[2]) +
                         W(eps) *  W(eta) * (_z[7] - _z[3])); };


public:

    JacobiMatrix(const std::array<double, 8>& x
               , const std::array<double, 8>& y
               , const std::array<double, 8>& z) : _x(x), _y(y), _z(z) {};
    ~JacobiMatrix() {};
    //static void SetValues(const std::array<double, 8>& x
    //                    , const std::array<double, 8>& y
    //                    , const std::array<double, 8>& z);
    
    /*
    inline auto dxde(const double& eps, const double& eta, const double& zeta) -> double;
    inline auto dyde(const double& eps, const double& eta, const double& zeta) -> double;
    inline auto dzde(const double& eps, const double& eta, const double& zeta) -> double;

    inline auto dxdn(const double& eps, const double& eta, const double& zeta) -> double;
    inline auto dydn(const double& eps, const double& eta, const double& zeta) -> double;
    inline auto dzdn(const double& eps, const double& eta, const double& zeta) -> double;

    inline auto dxdc(const double& eps, const double& eta, const double& zeta) -> double;
    inline auto dydc(const double& eps, const double& eta, const double& zeta) -> double;
    inline auto dzdc(const double& eps, const double& eta, const double& zeta) -> double;
    */

    //static std::function<double(double, double, double)> const GetValueAt(size_t i, size_t j);
    //static std::function<double(double, double, double)> const GetValueAtInverse(size_t i, size_t j);
    //static std::function<double(double, double, double)> const GetValueAtInverseNoDet(size_t i, size_t j);
    //static std::function<double(double, double, double)> const GetValueAtTransposed(size_t i, size_t j);
    //static std::function<double(double, double, double)> const GetDeterminant();

    auto get_at(const size_t& i, const size_t& j)                  -> std::function<double(double, double, double)>;
    auto operator()(const size_t& i, const size_t& j)              -> std::function<double(double, double, double)>;
    auto get_at_inverse(const size_t& i, const size_t& j)          -> std::function<double(double, double, double)>;
    auto get_at_inverse_no_det(const size_t& i, const size_t& j)   -> std::function<double(double, double, double)>;
    auto get_at_transposed(const size_t& i, const size_t& j)       -> std::function<double(double, double, double)>;
    auto det()                                                     -> std::function<double(double, double, double)>;
    auto det(const double& t0, const double& t1, const double& t2) -> double;
};