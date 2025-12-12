#pragma once
#include "pch.h"
#include <algorithm>
#include "../IMeshGenerator.h"
#include "../IMeshBuffer.h"

template <typename T>
class SimpleCartesian3DMeshGenerator final : public IMeshGenerator {
private:
	SimpleCartesian3DBuffer _buffer;			// IBuffer?
	std::shared_ptr<CartesianMesh<T>> _mesh;
	void generate_points() override {
		auto nodes_x_generator = [this]() mutable -> std::vector<double_t> {
			std::vector<double_t> x{};
			for (size_t i(0); i < _buffer.points_x().size() - 1; ++i) {
				decltype(auto) n = _buffer.points_x_delimeters()[i].first;
				decltype(auto) k = _buffer.points_x_delimeters()[i].second;
				decltype(auto) x0_i = _buffer.points_x()[i];
				decltype(auto) x1_i = _buffer.points_x()[i + 1];

				double_t delimeter(0.0);
				for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
				auto deltX = (x1_i - x0_i) / delimeter;

				double_t sum(0.0);
				for (size_t ii(0); ii < n; ++ii) {
					x.push_back(x0_i + deltX * sum);
					sum += pow(k, ii);
				}
				_mesh->_immutable_x_indexes[i + 1] = x.size();
			}
			x.push_back(_buffer.points_x().back());
			return x;
			};

		auto nodes_y_generator = [this]() mutable -> std::vector<double_t> {
			std::vector<double_t> y{};
			for (size_t i(0); i < _buffer.points_y().size() - 1; ++i) {
				decltype(auto) n = _buffer.points_y_delimeters()[i].first;
				decltype(auto) k = _buffer.points_y_delimeters()[i].second;
				decltype(auto) y0_i = _buffer.points_y()[i];
				decltype(auto) y1_i = _buffer.points_y()[i + 1];

				double_t delimeter(0.0);
				for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
				auto deltY = (y1_i - y0_i) / delimeter;

				double_t sum(0.0);
				for (size_t ii(0); ii < n; ++ii) {
					y.push_back(y0_i + deltY * sum);
					sum += pow(k, ii);
				}
				_mesh->_immutable_y_indexes[i + 1] = y.size();
			}
			y.push_back(_buffer.points_y().back());
			return y;
			};

		auto nodes_z_generator = [this]() mutable -> std::vector<double_t> {
			std::vector<double_t> z{};
			for (size_t i(0); i < _buffer.points_z().size() - 1; ++i) {
				decltype(auto) n = _buffer.points_z_delimeters()[i].first;
				decltype(auto) k = _buffer.points_z_delimeters()[i].second;
				decltype(auto) z0_i = _buffer.points_z()[i];
				decltype(auto) z1_i = _buffer.points_z()[i + 1];

				double_t delimeter(0.0);
				for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
				decltype(auto) deltZ = (z1_i - z0_i) / delimeter;

				double_t sum(0.0);
				for (size_t ii(0); ii < n; ++ii) {
					z.push_back(z0_i + deltZ * sum);
					sum += pow(k, ii);
				}
				_mesh->_immutable_z_indexes[i + 1] = z.size();
			}
			z.push_back(_buffer.points_z().back());
			return z;
			};

		decltype(auto) x = nodes_x_generator();
		decltype(auto) y = nodes_y_generator();
		decltype(auto) z = nodes_z_generator();
		_mesh->_x = x;
		_mesh->_y = y;
		_mesh->_z = z;
		_mesh->_points = {}; 
		decltype(auto) sx = _mesh->_x.size();
		decltype(auto) sxy = _mesh->_x.size() * _mesh->_y.size();
		for (size_t k(0); k < z.size(); ++k)
			for (size_t j(0); j < y.size(); ++j)
				for (size_t i(0); i < x.size(); ++i)
					_mesh->_points.push_back(std::make_shared<PointXYZ>(x[i], y[j], z[k]));

	}
	

	/*
	* std::array<double_t, 3> CartesianBuilder::select_element_parameters(const CartesianMesh& mesh,
                                                                    const double_t x_min, const double_t x_max,
                                                                    const double_t y_min, const double_t y_max,
                                                                    const double_t z_min, const double_t z_max) {
    for (const auto& area : _ab->_areas)
        if (_ab->_nodes_x[area.area[0]] <= x_min && x_max <= _ab->_nodes_x[area.area[1]] &&
            _ab->_nodes_y[area.area[2]] <= y_min && y_max <= _ab->_nodes_y[area.area[3]] &&
            _ab->_nodes_z[area.area[4]] <= z_min && z_max <= _ab->_nodes_z[area.area[5]])
            return std::array<double_t, 3>  {area.mu, area.gamma, area.sigma};
}
	*/


	void generate_elements() override {

		auto select_element_parameters = [this](const double_t x_min, const double_t x_max,
												const double_t y_min, const double_t y_max,
												const double_t z_min, const double_t z_max) -> std::array<double_t, 3> {
				for (const auto& area : _buffer.areas())
					if (_buffer.points_x()[area.points_indexes[0]] <= x_min && x_max <= _buffer.points_x()[area.points_indexes[1]] &&
						_buffer.points_y()[area.points_indexes[2]] <= y_min && y_max <= _buffer.points_y()[area.points_indexes[3]] &&
						_buffer.points_z()[area.points_indexes[4]] <= z_min && z_max <= _buffer.points_z()[area.points_indexes[5]])
						return std::array<double_t, 3> {area.mu, area.sigma, area.gamma};
			};

		auto rx = _mesh->_x.size() - 1;
		auto ry = _mesh->_y.size() - 1;
		auto nx = _mesh->_x.size();
		auto ny = _mesh->_y.size();
		auto nz = _mesh->_z.size();
		auto rxy = rx * ny + ry * nx;
		auto nxy = nx * ny;

		for (size_t k(0); k < _mesh->_z.size() - 1; ++k)
			for (size_t j(0); j < _mesh->_y.size() - 1; ++j)
				for (size_t i(0); i < _mesh->_x.size() - 1; ++i) {
					decltype(auto) curr = i + j * (nx + rx) + k * (rxy + nxy);


					//auto parameters = select_element_parameters(
					//	_mesh->_points[_mesh->_edges[curr].p1_index].x, mesh._points[mesh._ribs[curr].p1_index].x,
					//	_mesh->_points[_mesh->_edges[curr + rx].p1_index].y, mesh._points[mesh._ribs[curr + rx].p2_index].y,
					//	_mesh->_points[_mesh->_edges[curr + rxy - j * rx].p1_index].z, mesh._points[mesh._ribs[curr + rxy - j * rx].p2_index].z);

					auto coefs = select_element_parameters(_mesh->_x[i], _mesh->_x[i + 1],
														   _mesh->_y[j], _mesh->_y[j + 1],
														   _mesh->_z[k], _mesh->_z[k + 1]);

					std::vector<size_t> arr_i = { 
						curr, curr + rx, curr + rx + 1, curr + rx + nx,
						curr + rxy - j * rx, curr + rxy + 1 - j * rx, curr + rxy + nx - j * rx, curr + rxy + nx + 1 - j * rx,
						curr + rxy + nxy, curr + rxy + nxy + rx, curr + rxy + nxy + rx + 1, curr + rxy + nxy + rx + nx };

					_mesh->_elements_indexes.push_back(arr_i);
					T fig(coefs[0], coefs[2], coefs[1]);
					_mesh->_elements.push_back(fig);
					// Change to vector elements
					//mesh._points_elements.emplace_back(std::array<size_t, 8> {},
					//                                        coefs[0], coefs[1], coefs[2]);
				}
	}

	void generate_edges() override {
		decltype(auto) nx = _mesh->_x.size(); decltype(auto) ny = _mesh->_y.size(); decltype(auto) nz = _mesh->_z.size();
		decltype(auto) nxy = nx * ny;
		for (size_t k(0); k < nz; ++k) {
			for (size_t j(0); j < ny; ++j) {
				for (size_t i(0); i < nx - 1; ++i)
					_mesh->_edges.push_back(Edge(k * nxy + nx * j + i, k * nxy + nx * j + i + 1));
				if (j != ny - 1)
					for (size_t i(0); i < nx; ++i)
						_mesh->_edges.push_back(Edge(k * nxy + nx * j + i, k * nxy + nx * (j + 1) + i));
			}
			if (k != nz - 1)
				for (size_t j(0); j < ny; ++j)
					for (size_t i(0); i < nx; ++i)
						_mesh->_edges.push_back(Edge(k * nxy + nx * j + i, (k + 1) * nxy + nx * j + i));
		}
	}
	
	void generate_borders() override {
		for (auto& border : _mesh->_immutable_borders_indexes) {
			border[2] = _mesh->_immutable_x_indexes[border[2]];
			border[3] = _mesh->_immutable_x_indexes[border[3]];
			border[4] = _mesh->_immutable_y_indexes[border[4]];
			border[5] = _mesh->_immutable_y_indexes[border[5]];
			border[6] = _mesh->_immutable_z_indexes[border[6]];
			border[7] = _mesh->_immutable_z_indexes[border[7]];
		}

		decltype(auto) nx = _mesh->_x.size();
		decltype(auto) ny = _mesh->_y.size();
		decltype(auto) nz = _mesh->_z.size();
		decltype(auto) nxny = nx * ny;
		decltype(auto) rxy = (nx - 1) * ny + (ny - 1) * nx;



		// XY0
		for (size_t i(0); i < ny - 1; ++i)
			for (size_t j(0); j < nx - 1; ++j) {
				decltype(auto) brdr = std::make_shared<Border3D>(1, 1, 
					std::array<size_t, 4> {i * (2 * nx - 1) + j,
										   i * (2 * nx - 1) + j + nx - 1,
										   i * (2 * nx - 1) + j + nx,
										   i * (2 * nx - 1) + j + nx + nx - 1});
				_mesh->_borders.push_back(brdr);
			}
				//mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {i* (2 * nx - 1) + j,
				//	i* (2 * nx - 1) + j + nx - 1,
				//	i* (2 * nx - 1) + j + nx,
				//	i* (2 * nx - 1) + j + nx + nx - 1});

		// X0Z
		for (size_t i(0); i < nz - 1; ++i)
			for (size_t j(0); j < nx - 1; ++j) {
				decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
					std::array<size_t, 4> {i* (rxy + nxny) + j,
					i* (rxy + nxny) + j + rxy,
					i* (rxy + nxny) + j + rxy + 1,
					i* (rxy + nxny) + j + rxy + nxny});
				_mesh->_borders.push_back(brdr);
			}
				//mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {i* (rxy + nxny) + j,
				//	i* (rxy + nxny) + j + rxy,
				//	i* (rxy + nxny) + j + rxy + 1,
				//	i* (rxy + nxny) + j + rxy + nxny});

		// 0YZ
		for (size_t i(0); i < nz - 1; ++i)
			for (size_t j(0); j < ny - 1; ++j) {
				decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
					std::array<size_t, 4> {nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1),
					rxy + i * (rxy + nxny) + j * nx,
					rxy + nx + i * (rxy + nxny) + j * nx,
					rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1)});
				_mesh->_borders.push_back(brdr);
			}
				//mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1),
				//	rxy + i * (rxy + nxny) + j * nx,
				//	rxy + nx + i * (rxy + nxny) + j * nx,
				//	rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1)});

		// XY1
		for (size_t i(0); i < ny - 1; ++i)
			for (size_t j = 0; j < nx - 1; ++j) {
				decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
					std::array<size_t, 4> {(nz - 1)* (rxy + nxny) + j + i * (2 * nx - 1),
					(nz - 1)* (rxy + nxny) + nx - 1 + j + i * (2 * nx - 1),
					(nz - 1)* (rxy + nxny) + nx + j + i * (2 * nx - 1),
					(nz - 1)* (rxy + nxny) + nx + nx - 1 + j + i * (2 * nx - 1)});
				_mesh->_borders.push_back(brdr);

			}
				//mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {(nz - 1)* (rxy + nxny) + j + i * (2 * nx - 1),
				//	(nz - 1)* (rxy + nxny) + nx - 1 + j + i * (2 * nx - 1),
				//	(nz - 1)* (rxy + nxny) + nx + j + i * (2 * nx - 1),
				//	(nz - 1)* (rxy + nxny) + nx + nx - 1 + j + i * (2 * nx - 1)});

		// X1Z
		for (size_t i(0); i < nz - 1; ++i)
			for (size_t j(0); j < nx - 1; ++j) {
				decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
					std::array<size_t, 4> {nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1,
					rxy + i * (rxy + nxny) + j * nx + nx - 1,
					rxy + nx + i * (rxy + nxny) + j * nx + nx - 1,
					rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1});
				_mesh->_borders.push_back(brdr);
			}
				//mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {(ny - 1)* nx + (ny - 1) * (nx - 1) + j + i * (rxy + nxny),
				//	(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny - 1 + j + i * (rxy + nxny),
				//	(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + i * (rxy + nxny),
				//	(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + rxy + i * (rxy + nxny)});

		// 1YZ
		for (size_t i(0); i < nz - 1; ++i)
			for (size_t j(0); j < ny - 1; ++j) {
				decltype(auto) brdr = std::make_shared<Border3D>(1, 1,
					std::array<size_t, 4> {(ny - 1)* nx + (ny - 1) * (nx - 1) + j + i * (rxy + nxny),
					(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny - 1 + j + i * (rxy + nxny),
					(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + i * (rxy + nxny),
					(ny - 1)* nx + (ny - 1) * (nx - 1) + nxny + j + rxy + i * (rxy + nxny)});
				_mesh->_borders.push_back(brdr);
			}
				//mesh._borders.emplace_back(1, 1, std::array<size_t, 4> {nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1,
				//	rxy + i * (rxy + nxny) + j * nx + nx - 1,
				//	rxy + nx + i * (rxy + nxny) + j * nx + nx - 1,
				//	rxy + nxny + nx - 1 + i * (rxy + nxny) + j * (2 * nx - 1) + nx - 1});


	}
public:
	SimpleCartesian3DMeshGenerator() {};

	SimpleCartesian3DMeshGenerator(const SimpleCartesian3DBuffer& buffer) : _buffer(buffer) {
		_mesh = std::make_shared<CartesianMesh<T>>();
		_mesh->_mesh_info = std::make_shared<SimpleCartesian3DBuffer>(buffer);
	};

	~SimpleCartesian3DMeshGenerator() {};
	auto generate() -> std::shared_ptr<IMesh> override {
		auto lgr = std::make_unique<FileLogger>();
		try {
			decltype(auto) areas = _buffer.areas();
			for (size_t i(0); i < areas.size(); ++i) {
				_mesh->_immutable_elements_indexes.push_back({});
				for (const auto& index : areas[i].points_indexes)
					_mesh->_immutable_elements_indexes[i].push_back(index);
				T paral(areas[i].mu, areas[i].sigma, areas[i].gamma);
				_mesh->_immutable_elements.push_back(paral);
			}
			_mesh->_immutable_borders_indexes = _buffer.borders_indexes();

			_mesh->_immutable_x.resize(_buffer.points_x().size());
			_mesh->_immutable_x_indexes.resize(_buffer.points_x().size());
			std::iota(_mesh->_immutable_x_indexes.begin(), _mesh->_immutable_x_indexes.end(), 0);
			
			_mesh->_immutable_y.resize(_buffer.points_y().size());
			_mesh->_immutable_y_indexes.resize(_buffer.points_y().size());
			std::iota(_mesh->_immutable_y_indexes.begin(), _mesh->_immutable_y_indexes.end(), 0);

			_mesh->_immutable_z.resize(_buffer.points_z().size());
			_mesh->_immutable_z_indexes.resize(_buffer.points_z().size());
			std::iota(_mesh->_immutable_z_indexes.begin(), _mesh->_immutable_z_indexes.end(), 0);

			generate_points();
			generate_edges();
			generate_elements();
			generate_borders();
			return _mesh;
		}
		catch (const std::exception& ex) {
			lgr->write_alert_message(ex.what());
		}
	}
};