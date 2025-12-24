#pragma once
#include "pch.h"
#include "../IMeshElement.h"

class Rectangle final : public IMeshElement {
private:

	double_t _r0;
	double_t _r1;
	double_t _z0;
	double_t _z1;

	double_t _hr;
	double_t _hz;
	double_t _d;


	double_t _mu;
	double_t _sigma;
	double_t _gamma;


	std::array<std::array<double_t, 2>, 2> _g = {{{ 1.0, -1.0},
												  {-1.0,  1.0}}};
	std::array<std::array<double_t, 2>, 2> _mz = {{{2.0, 1.0},
												   {1.0, 2.0}}};
	std::array<std::array<double_t, 2>, 2> _m1r = {{{2.0, 1.0},
													{1.0, 2.0}}};
	std::array<std::array<double_t, 2>, 2> _m2r = {{{1.0, 1.0},
													{1.0, 3.0}}};
	std::array<std::array<double_t, 2>, 2> _gr{};
	std::array<std::array<double_t, 2>, 2> _mr{};
	std::array<std::array<double_t, 2>, 2> _gz{};

	std::array<std::array<double_t, 2>, 2> _mr1;
	std::array<std::array<double_t, 2>, 2> _mr2 = { { {-3.0, 1.0},
													  { 1.0, 1.0} } };
	std::array<std::array<double_t, 2>, 2> _mrr{};



public:
	// Just for testing
	inline auto mu() const noexcept -> double_t { return _mu; }
	inline auto sigma() const noexcept -> double_t { return _sigma; }
	inline auto gamma() const noexcept -> double_t { return _gamma; }


	Rectangle() : _mu(0.0), _sigma(0.0), _gamma(0.0) {};
	Rectangle(double_t mu, double_t sigma, double_t gamma) :
		_mu(mu), _sigma(sigma), _gamma(gamma) { };
	
	Rectangle(const std::vector<std::shared_ptr<IPoint>>& points, double_t mu, double_t sigma, double_t gamma) :
		_mu(mu), _sigma(sigma), _gamma(gamma) {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
		_r0 = p0->r; _z0 = p0->z; _r1 = p3->r; _z1 = p3->z;
		_hr = p3->r - p0->r;
		_hz = p3->z - p0->z;
		_d = _r0 / _hr;
		_mr1 = { { {(1.0 + _d) * (1.0 + _d), -_d * (1.0 + _d)},
				    {      -_d * (1.0 + _d),         _d * _d} } };
		for (size_t i(0); i < 2; i++)
			for (size_t j(0); j < 2; j++) {
				_gr[i][j] = ((_r0 + _hr * 0.5) / _hr) * _g[i][j];
				_mr[i][j] = (_hr / 6.0) * (_r0 * _m1r[i][j] + (_hr * 0.5) * _m2r[i][j]);
				_gz[i][j] = _g[i][j] / _hz;
				_mz[i][j] = (_hz / 6.0) * _mz[i][j];
				_mrr[i][j] = log(1.0 + 1.0 / _d) * _mr1[i][j] - _d * _g[i][j] + 0.5 * _mr2[i][j];
			}
	}
	
	Rectangle(const std::vector<std::shared_ptr<IPoint>>& points) : _mu(0.0), _sigma(0.0), _gamma(0.0) {
		decltype(auto) p0 = std::dynamic_pointer_cast<PointRZ>(points[0]);
		decltype(auto) p3 = std::dynamic_pointer_cast<PointRZ>(points[3]);
		_r0 = p0->r; _z0 = p0->z; _r1 = p3->r; _z1 = p3->z;
		_hr = p3->r - p0->r;
		_hz = p3->z - p0->z;
		_d = _r0 / _hr;
		_mr1 = { { {(1.0 + _d) * (1.0 + _d), -_d * (1.0 + _d)},
				    {      -_d * (1.0 + _d),         _d * _d} } };
		for (size_t i(0); i < 2; i++)
			for (size_t j(0); j < 2; j++) {
				_gr[i][j] = ((_r0 + _hr * 0.5) / _hr) * _g[i][j];
				_mr[i][j] = (_hr / 6.0) * (_r0 * _m1r[i][j] + (_hr * 0.5) * _m2r[i][j]);
				_gz[i][j] = _g[i][j] / _hz;
				_mz[i][j] = (_hz / 6.0) * _mz[i][j];
				_mrr[i][j] = log(1.0 + 1.0 / _d) * _mr1[i][j] - _d * _g[i][j] + 0.5 * _mr2[i][j];
			}
	}
	
	~Rectangle() {};

	auto 
	generate_stiffness_matrix() const -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			DenseMatrix M(4);
			for (size_t i(0); i < 4; ++i)
				for (size_t j(0); j < 4; ++j)
					M(i, j) = (_gr[i % 2][j % 2] * _mz[i / 2][j / 2] + _mr[i % 2][j % 2] * _gz[i / 2][j / 2]);
					//M(i, j) = (1.0 / _mu) * (_gr[i % 2][j % 2] * _mz[i / 2][j / 2] + _mr[i % 2][j % 2] * _gz[i / 2][j / 2]);
			return M;
		}
		catch (const std::runtime_error& rt_ex) {
			lgr->write_alert_message("Failure at Rectangle::generate_stiffness_matrix: " + std::string(rt_ex.what()));
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in Rectangle::generate_stiffness_matrix: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty Matrix");
			return DenseMatrix(4);
		}		
	}
	
	auto 
	generate_mass_matrix() const -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			DenseMatrix M(4);
			for (size_t i(0); i < 4; ++i)
				for (size_t j(0); j < 4; ++j)
					M(i, j) = _mr[i % 2][j % 2] * _mz[i / 2][j / 2];
					//M(i, j) = _sigma * (_mr[i % 2][j % 2] * _mz[i / 2][j / 2]);
			return M;
		}
		catch (const std::runtime_error& rt_ex) {
			lgr->write_alert_message("Failure at Rectangle::generate_mass_matrix: " + std::string(rt_ex.what()));
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in Rectangle::generate_mass_matrix: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty Matrix");
			return DenseMatrix(4);
		}
	}
	
	auto 
	generate_potential_matrix() const -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			DenseMatrix M(4);
			for (size_t i(0); i < 4; ++i)
				for (size_t j(0); j < 4; ++j)
					M(i, j) = _mrr[i % 2][j % 2] * _mz[i / 2][j / 2];
					//M(i, j) = (1.0 / _mu) * (_mrr[i % 2][j % 2] * _mz[i / 2][j / 2]);
			return M;
		}
		catch (const std::runtime_error& rt_ex) {
			lgr->write_alert_message("Failure at Rectangle::generate_stiffness_matrix: " + std::string(rt_ex.what()));
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in Rectangle::generate_stiffness_matrix: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty Matrix");
			return DenseMatrix(4);
		}
	}
	
	auto 
	generate_vector(double_t  t, std::variant<function2D, function3D> f) const -> Vector override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			Vector V(4);
			V(0) = _mr[0][0] * _mz[0][0] * std::get<function2D>(f)(_r0, _z0, t) +
				   _mr[0][1] * _mz[0][0] * std::get<function2D>(f)(_r1, _z0, t) +
				   _mr[0][0] * _mz[0][1] * std::get<function2D>(f)(_r0, _z1, t) +
				   _mr[0][1] * _mz[0][1] * std::get<function2D>(f)(_r1, _z1, t);
			V(1) = _mr[1][0] * _mz[0][0] * std::get<function2D>(f)(_r0, _z0, t) +
				   _mr[1][1] * _mz[0][0] * std::get<function2D>(f)(_r1, _z0, t) +
				   _mr[1][0] * _mz[0][1] * std::get<function2D>(f)(_r0, _z1, t) +
				   _mr[1][1] * _mz[0][1] * std::get<function2D>(f)(_r1, _z1, t);
			V(2) = _mr[0][0] * _mz[1][0] * std::get<function2D>(f)(_r0, _z0, t) +
				   _mr[0][1] * _mz[1][0] * std::get<function2D>(f)(_r1, _z0, t) +
				   _mr[0][0] * _mz[1][1] * std::get<function2D>(f)(_r0, _z1, t) +
				   _mr[0][1] * _mz[1][1] * std::get<function2D>(f)(_r1, _z1, t);
			V(3) = _mr[1][0] * _mz[1][0] * std::get<function2D>(f)(_r0, _z0, t) +
				   _mr[1][1] * _mz[1][0] * std::get<function2D>(f)(_r1, _z0, t) +
				   _mr[1][0] * _mz[1][1] * std::get<function2D>(f)(_r0, _z1, t) +
				   _mr[1][1] * _mz[1][1] * std::get<function2D>(f)(_r1, _z1, t);
			return V;
		}
		catch (const std::runtime_error& rt_ex) {
			lgr->write_alert_message("Failure at Rectangle::generate_vector: " + std::string(rt_ex.what()));
		}
		catch (const std::exception& ex) {
			lgr->write_warning_message("Unexpected exception in Rectangle::generate_vector: " + std::string(ex.what()));
			lgr->write_warning_message("Returned empty Vector");
			return Vector(4);
		}
	}
};