#pragma once
#include "pch.h"
#include "../IMeshElement.h"

/*
class LocalMatrixG2D final : public ILocalMatrix {
private:
	double_t _lambda;

	const size_t _ksize = 4;
	double_t _rk0 = 0.0;
	double_t _hr = 0.0;
	double_t _hz = 0.0;

	std::array<std::array<double_t, 2>, 2> _g = { { { 1.0, -1.0},
													{-1.0,  1.0} } };
	std::array<std::array<double_t, 2>, 2> _mz = { { {2.0, 1.0},
													 {1.0, 2.0} } };
	std::array<std::array<double_t, 2>, 2> _m1r = { { {2.0, 1.0},
													  {1.0, 2.0} } };
	std::array<std::array<double_t, 2>, 2> _m2r = { { {1.0, 1.0},
													  {1.0, 3.0} } };
	std::array<std::array<double_t, 2>, 2> _gr{};
	std::array<std::array<double_t, 2>, 2> _mr{};
	std::array<std::array<double_t, 2>, 2> _gz{};

public:
	LocalMatrixG2D(const LocalElement& local_element, const std::vector<Point2D>& points, const double_t klambda);
	~LocalMatrixG2D() {}
	double_t operator() (size_t i, size_t j) const override;
	inline size_t get_size() const override { return _ksize; }
};

LocalMatrixG2D::LocalMatrixG2D(const LocalElement& local_element, const std::vector<Point2D>& points, const double_t klambda) {
	_lambda = 1.0 / klambda;
	_rk0 = points[local_element.area[0]].r;
	_hr = points[local_element.area[1]].r - points[local_element.area[0]].r;
	_hz = points[local_element.area[2]].z - points[local_element.area[0]].z;
	double_t d = _rk0 / _hr;

	for (size_t i(0); i < 2; i++)
		for (size_t j(0); j < 2; j++) {
			_gr[i][j] = ((_rk0 + _hr * 0.5) / _hr) * _g[i][j];
			_mr[i][j] = (_hr / 6.0) * (_rk0 * _m1r[i][j] + (_hr * 0.5) * _m2r[i][j]);
			_gz[i][j] = _g[i][j] / _hz;
			_mz[i][j] = (_hz / 6.0) * _mz[i][j];
		}
}

double_t LocalMatrixG2D::operator()(size_t i, size_t j) const {
	if (i > 3 || j > 3) throw std::exception("Local matrix getter out of range");
	return _lambda * (_gr[i % 2][j % 2] * _mz[i / 2][j / 2] + _mr[i % 2][j % 2] * _gz[i / 2][j / 2]);
}*/

/*
class LocalMatrixM2D final : public ILocalMatrix {
private:
	double_t _lambda;
	const size_t _ksize = 4;

	double_t _rk0 = 0.0;
	double_t _hr = 0.0;
	double_t _hz = 0.0;

	// Additional for Mr;
	std::array<std::array<double_t, 2>, 2> _m1r = { { {2.0, 1.0},
													  {1.0, 2.0} } };
	std::array<std::array<double_t, 2>, 2> _m2r = { { {1.0, 1.0},
													  {1.0, 3.0} } };

	std::array<std::array<double_t, 2>, 2> _mz = { { {2.0, 1.0},
													 {1.0, 2.0} } };

	std::array<std::array<double_t, 2>, 2> _mr{};
public:
	LocalMatrixM2D(const LocalElement& local_element, const std::vector<Point2D>& points, const double_t klambda);
	~LocalMatrixM2D() {}
	double_t operator() (size_t i, size_t j) const override;
	inline size_t get_size() const override { return _ksize; }
};

LocalMatrixM2D::LocalMatrixM2D(const LocalElement& local_element, const std::vector<Point2D>& points, const double_t klambda) {
	_lambda = klambda;
	_rk0 = points[local_element.area[0]].r;
	_hr = points[local_element.area[1]].r - points[local_element.area[0]].r;
	_hz = points[local_element.area[2]].z - points[local_element.area[0]].z;
	double_t d = _rk0 / _hr;
	for (size_t i(0); i < 2; i++)
		for (size_t j(0); j < 2; j++) {
			_mr[i][j] = (_hr / 6.0) * (_rk0 * _m1r[i][j] + (_hr * 0.5) * _m2r[i][j]);
			_mz[i][j] = (_hz / 6.0) * _mz[i][j];
		}
}

double_t LocalMatrixM2D::operator()(size_t i, size_t j) const {
	if (i > 3 || j > 3) throw std::exception("Local matrix getter out of range");
	return _lambda * (_mr[i % 2][j % 2] * _mz[i / 2][j / 2]);
}
*/

/*
class LocalMatrixMrr2D final : public ILocalMatrix {
private:
	double_t _lambda;

	const size_t _ksize = 4;
	double_t _rk0 = 0.0;
	double_t _hr = 0.0;
	double_t _hz = 0.0;

	// Additional for Mrr.
	std::array<std::array<double_t, 2>, 2> _mr1;
	std::array<std::array<double_t, 2>, 2> _mr2 = { { {-3.0, 1.0},
													  { 1.0, 1.0} } };


	std::array<std::array<double_t, 2>, 2> _mr{};
	std::array<std::array<double_t, 2>, 2> _mrr{};
public:
	LocalMatrixMrr2D(const LocalElement& local_element, const std::vector<Point2D>& points, const double_t klambda);
	~LocalMatrixMrr2D() {}
	double_t operator() (size_t i, size_t j) const override;
	inline size_t get_size() const override { return _ksize; }
};

LocalMatrixMrr2D::LocalMatrixMrr2D(const LocalElement& local_element, const std::vector<Point2D>& points, const double_t klambda) {
	_lambda = 1.0 / klambda;
	_rk0 = points[local_element.area[0]].r;
	_hr = points[local_element.area[1]].r - points[local_element.area[0]].r;
	_hz = points[local_element.area[2]].z - points[local_element.area[0]].z;
	double_t d = _rk0 / _hr;
	_mr1 = { { {(1 + d) * (1 + d), -d * (1 + d)},
			   {     -d * (1 + d),        d * d} } };
	for (size_t i(0); i < 2; i++)
		for (size_t j(0); j < 2; j++) {
			auto a = log(1.0 + 1.0 / d);
			_mrr[i][j] = log(1.0 + 1.0 / d) * _mr1[i][j] - d * _g[i][j] + 0.5 * _mr2[i][j];
			_mz[i][j] = (_hz / 6.0) * _mz[i][j];
		}
}

double_t LocalMatrixMrr2D::operator()(size_t i, size_t j) const {
	if (i > 3 || j > 3) throw std::exception("Local matrix getter out of range");
	return _lambda * (_mrr[i % 2][j % 2] * _mz[i / 2][j / 2]);
}
*/

/*
class LocalVector2D final : public ILocalVector {
private:
	const size_t _ksize = 4;

	double_t _r0;
	double_t _r1;
	double_t _z0;
	double_t _z1;
	double_t _hr;
	double_t _hz;
	double_t _t;

	std::array<std::array<double_t, 2>, 2> _m2r = { {{1.0, 1.0},
													{1.0, 3.0}} };
	std::array<std::array<double_t, 2>, 2> _mz = { {{2.0, 1.0},
													{1.0, 2.0}} };
	std::array<std::array<double_t, 2>, 2> _m1r = { {{2.0, 1.0},
													{1.0, 2.0}} };
	std::array<std::array<double_t, 2>, 2> _mr;

public:
	LocalVector2D(const LocalElement& local_element, const std::vector<Point2D>& points, double_t time);
	~LocalVector2D() {};

	double_t operator() (size_t i) const override;
	inline size_t get_size() const override { return _ksize; }
};



LocalVector2D::LocalVector2D(const LocalElement& local_element, const std::vector<Point2D>& points, double_t time) {
	_r0 = points[local_element.area[0]].r;
	_r1 = points[local_element.area[1]].r;
	_t = time;
	_z0 = points[local_element.area[0]].z;
	_z1 = points[local_element.area[2]].z;
	_hr = _r1 - _r0;
	_hz = _z1 - _z0;
	for (size_t i(0); i < 2; i++)
		for (size_t j(0); j < 2; j++) {
			_mr[i][j] = (_hr / 6.0) * (_r0 * _m1r[i][j] + (_hr / 2.0) * _m2r[i][j]);
			_mz[i][j] = (_hz / 6.0) * _mz[i][j];
		}
}

double_t LocalVector2D::operator()(size_t i) const {
	switch (i) {
	case 0:
		return _mr[0][0] * _mz[0][0] * Functions::F(_r0, _z0, _t) +
			_mr[0][1] * _mz[0][0] * Functions::F(_r1, _z0, _t) +
			_mr[0][0] * _mz[0][1] * Functions::F(_r0, _z1, _t) +
			_mr[0][1] * _mz[0][1] * Functions::F(_r1, _z1, _t);
	case 1:
		return _mr[1][0] * _mz[0][0] * Functions::F(_r0, _z0, _t) +
			_mr[1][1] * _mz[0][0] * Functions::F(_r1, _z0, _t) +
			_mr[1][0] * _mz[0][1] * Functions::F(_r0, _z1, _t) +
			_mr[1][1] * _mz[0][1] * Functions::F(_r1, _z1, _t);
	case 2:
		return _mr[0][0] * _mz[1][0] * Functions::F(_r0, _z0, _t) +
			_mr[0][1] * _mz[1][0] * Functions::F(_r1, _z0, _t) +
			_mr[0][0] * _mz[1][1] * Functions::F(_r0, _z1, _t) +
			_mr[0][1] * _mz[1][1] * Functions::F(_r1, _z1, _t);
	case 3:
		return _mr[1][0] * _mz[1][0] * Functions::F(_r0, _z0, _t) +
			_mr[1][1] * _mz[1][0] * Functions::F(_r1, _z0, _t) +
			_mr[1][0] * _mz[1][1] * Functions::F(_r0, _z1, _t) +
			_mr[1][1] * _mz[1][1] * Functions::F(_r1, _z1, _t);
	default:
		throw std::exception("Local vector out of range");
	}
}
*/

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


	Rectangle() : _mu(0.0), _sigma(0.0), _gamma(0.0) {
	
	};
	Rectangle(double_t mu,	double_t sigma, double_t gamma) : 
			 _mu(mu), _sigma(sigma), _gamma(gamma) {

	};
	
	Rectangle(std::vector<std::shared_ptr<IPoint>> points, double_t mu, double_t sigma, double_t gamma) :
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
	
	~Rectangle() {};

	auto 
	generate_stiffness_matrix() -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			DenseMatrix M(4);
			for (size_t i(0); i < 4; ++i)
				for (size_t j(0); j < 4; ++j)
					M(i, j) = (1.0 / _mu) * (_gr[i % 2][j % 2] * _mz[i / 2][j / 2] + _mr[i % 2][j % 2] * _gz[i / 2][j / 2]);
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
	generate_mass_matrix() -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			DenseMatrix M(4);
			for (size_t i(0); i < 4; ++i)
				for (size_t j(0); j < 4; ++j)
					M(i, j) = _sigma * (_mr[i % 2][j % 2] * _mz[i / 2][j / 2]);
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
	generate_potential_matrix() -> DenseMatrix override {
		decltype(auto) lgr = std::make_unique<FileLogger>();
		try {
			DenseMatrix M(4);
			for (size_t i(0); i < 4; ++i)
				for (size_t j(0); j < 4; ++j)
					M(i, j) = (1.0 / _mu) * (_mrr[i % 2][j % 2] * _mz[i / 2][j / 2]);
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
	generate_vector(double_t  t, std::variant<function2D, function3D> f) -> Vector override {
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