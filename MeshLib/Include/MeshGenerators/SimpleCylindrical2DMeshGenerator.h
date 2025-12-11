#pragma once
//#include "pch.h"
#include <algorithm>
#include "../IMeshGenerator.h"
#include "../MeshBuffers.h"

//template <typename T>
//class SimpleCylindrical2DMeshGenerator final : public IMeshGenerator<T> {
class SimpleCylindrical2DMeshGenerator final : public IMeshGenerator {
private:
	SimpleCylindrical2DBuffer _buffer;
	std::shared_ptr<CylindricalMesh> _mesh;
	
	void generate_points() override {
		auto nodes_r_generator = [this]() mutable -> std::vector<double_t> {
			std::vector<double_t> r{};
			for (size_t i(0); i < _buffer.points_r().size() - 1; ++i) {
				decltype(auto) n = _buffer.points_r_delimeters()[i].first;
				decltype(auto) k = _buffer.points_r_delimeters()[i].second;
				decltype(auto) r0_i = _buffer.points_r()[i]; 
				decltype(auto) r1_i = _buffer.points_r()[i + 1];

				double_t delimeter(0.0);
				for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
				auto deltR = (r1_i - r0_i) / delimeter;

				double_t sum(0.0);
				for (size_t ii(0); ii < n; ++ii) {
					r.push_back(r0_i + deltR * sum);
					sum += pow(k, ii);
				}
				_mesh->_immutable_r_indexes[i + 1] = r.size();
			}
			r.push_back(_buffer.points_r().back());
			return r;
			
			//for (size_t i(0); i < _ab->_nodes_r.size() - 1; ++i) {
			//	auto n = _ab->_nodes_r_partition_information[i].delimiters_amount;
			//	auto k = _ab->_nodes_r_partition_information[i].coefficient;
			//	auto r0_i = _ab->_nodes_r[i]; auto r1_i = _ab->_nodes_r[i + 1];
			//
			//	double_t delimeter(0.0);
			//	for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
			//	auto deltX = (r1_i - r0_i) / delimeter;
			//
			//	double_t sum(0.0);
			//	for (size_t ii(0); ii < n; ++ii) {
			//		mesh._r.push_back(r0_i + deltX * sum);
			//		sum += pow(k, ii);
			//	}
			//	mesh._immutable_r_indexes[i + 1] = mesh._r.size();
			//}
			//mesh._r.push_back(*(_ab->_nodes_r.rbegin()));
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
	
		decltype(auto) r = nodes_r_generator();
		decltype(auto) z = nodes_z_generator();
		_mesh->_r = r;
		_mesh->_z = z;
		_mesh->_points = {};
		auto sr = r.size();
		for (size_t j(0); j < z.size(); ++j)
			for (size_t i(0); i < r.size(); ++i) {
				_mesh->_points.push_back(std::make_shared<PointRZ>(r[i], z[j]));
				//mesh._points.emplace_back();
				//if (mesh._r.size() > 0) mesh._points[j * sr + i].r = mesh._r[i];
				//if (mesh._z.size() > 0) mesh._points[j * sr + i].z = mesh._z[j];
			}
	}
	
	/*
	std::array<double_t, 3> CylindricalBuilder::select_element_parameters(const CylindricalMesh& mesh,
		const double_t r_min, const double_t r_max,
		const double_t z_min, const double_t z_max)
	{
		for (const auto& area : _ab->_areas)
			if (_ab->_nodes_r[area.area[0]] <= r_min && r_max <= _ab->_nodes_r[area.area[1]] &&
				_ab->_nodes_z[area.area[2]] <= z_min && z_max <= _ab->_nodes_z[area.area[3]])
				return std::array<double_t, 3>  {area.mu, area.gamma, area.sigma};
	}
	*/


	void generate_elements() override {

		auto select_element_parameters = [this](const double_t r_min, const double_t r_max,
												const double_t z_min, const double_t z_max) -> std::array<double_t, 3> {
				for (const auto& area : _buffer.areas())
					if (_buffer.points_r()[area.points_indexes[0]] <= r_min && r_max <= _buffer.points_r()[area.points_indexes[1]] &&
						_buffer.points_z()[area.points_indexes[2]] <= z_min && z_max <= _buffer.points_z()[area.points_indexes[3]])
						return std::array<double_t, 3> {area.mu, area.sigma, area.gamma};
			};

		auto sr = _mesh->_r.size();
		for (size_t j(0); j < _mesh->_z.size() - 1; ++j)
			for (size_t i(0); i < _mesh->_r.size() - 1; ++i) {
				auto coefs = select_element_parameters(_mesh->_r[i], _mesh->_r[i + 1],
													   _mesh->_z[j], _mesh->_z[j + 1]);

				_mesh->_elements_indexes.emplace_back(std::vector<size_t>{ j * sr + i,       j * sr + i + 1,
																		  (j + 1) * sr + i, (j + 1) * sr + i + 1 });
				Rectangle fig(coefs[0], coefs[2], coefs[1]);
				_mesh->_elements.push_back(fig);
			}
	}

	void generate_edges() override {	}


	/*
	void CylindricalBuilder::generate_borders(CylindricalMesh& mesh) {
		for (auto& border : mesh._immutable_borders) {
			border.edges[0] = mesh._immutable_r_indexes[border.edges[0]];
			border.edges[1] = mesh._immutable_r_indexes[border.edges[1]];
			border.edges[2] = mesh._immutable_z_indexes[border.edges[2]];
			border.edges[3] = mesh._immutable_z_indexes[border.edges[3]];
		}

		auto sr = mesh._r.size();
		auto sz = mesh._z.size();
		for (const auto& border : mesh._immutable_borders) {
			if (border.edges[0] == border.edges[1] && border.edges[2] == border.edges[3])
				throw new std::runtime_error("Unexpected point border. Possible error in InputArea.txt. Check file and run again.");
			if (border.edges[0] == border.edges[1]) {   // border || oz
				for (size_t i(border.edges[0]); i < sr * sz - sr; i += sr) {
					mesh._borders.emplace_back(border.border_type, border.formula_num,
						std::pair<size_t, size_t> {i, i + sr});
				}
			}
			else if (border.edges[2] == border.edges[3]) {    // border || or
				for (size_t i(border.edges[0]); i < border.edges[1]; ++i) {
					mesh._borders.emplace_back(border.border_type, border.formula_num,
						std::pair<size_t, size_t> {border.edges[2] * sr + i,
						border.edges[2] * sr + i + 1});
				}
			}
			else throw new std::runtime_error("Unexpected diagonal border. Possible error in InputArea.txt. Check file and run again.");
		}
	}
	*/



	void generate_borders() override {
		for (auto& border :  _mesh->_immutable_borders_indexes) {
			border[2] = _mesh->_immutable_r_indexes[border[2]];
			border[3] = _mesh->_immutable_r_indexes[border[3]];
			border[4] = _mesh->_immutable_z_indexes[border[4]];
			border[5] = _mesh->_immutable_z_indexes[border[5]];
		}

		auto sr = _mesh->_r.size();
		auto sz = _mesh->_z.size();
		for (const auto& border : _mesh->_immutable_borders_indexes) {
			if (border[2] == border[3] && border[4] == border[5])
				throw new std::runtime_error("Unexpected point border. Possible error in InputArea.txt. Check file and run again.");
			if (border[2] == border[3]) {   // border || oz
				for (size_t i(border[2]); i < sr * sz - sr; i += sr) {
					decltype(auto) brdr = std::make_shared<Border2D>(border[0], border[1], i, i + sr);
					_mesh->_borders.push_back(brdr);
					//mesh._borders.emplace_back(border.border_type, border.formula_num,
					//	std::pair<size_t, size_t> {i, i + sr});
				}
			}
			else if (border[4] == border[5]) {    // border || or
				for (size_t i(border[2]); i < border[3]; ++i) {
					decltype(auto) brdr = std::make_shared<Border2D>(border[0], border[1], 
						border[4] * sr + i, border[4] * sr + i + 1);
					_mesh->_borders.push_back(brdr);
					//mesh._borders.emplace_back(border.border_type, border.formula_num,
					//	std::pair<size_t, size_t> {border.edges[2] * sr + i,
					//	border.edges[2] * sr + i + 1});
				}
			}
			else throw new std::runtime_error("Unexpected diagonal border. Possible error in InputArea.txt. Check file and run again.");
		}

	}

public:
	SimpleCylindrical2DMeshGenerator() {}
	SimpleCylindrical2DMeshGenerator(const SimpleCylindrical2DBuffer& buffer) : _buffer(buffer) {
		_mesh = std::make_shared<CylindricalMesh>();
		_mesh->_mesh_info = std::make_shared<SimpleCylindrical2DBuffer>(buffer);
	};
	~SimpleCylindrical2DMeshGenerator() {};
	
	//auto generate() const -> std::shared_ptr<Mesh<T>> override {
	//	auto lgr = std::make_unique<FileLogger>();
	//	try {
	//		_mesh = std::make_shared<Mesh<T>>();
	//
	//
	//
	//
	//		return _mesh;
	//	}
	//	catch (const std::exception& ex) {
	//		lgr->write_alert_message(ex.what());
	//	}
	//}
	
	auto generate() -> std::shared_ptr<IMesh> override {
		auto lgr = std::make_unique<FileLogger>();
		try {
			decltype(auto) areas = _buffer.areas();
			for (size_t i(0); i < areas.size(); ++i) {
				_mesh->_immutable_elements_indexes.push_back({});
				for (const auto& index : areas[i].points_indexes)
					_mesh->_immutable_elements_indexes[i].push_back(index);
				Rectangle rect(areas[i].mu, areas[i].sigma, areas[i].gamma);
				_mesh->_immutable_elements.push_back(rect);
			}
			_mesh->_immutable_borders_indexes = _buffer.borders_indexes();
			_mesh->_immutable_r.resize(_buffer.points_r().size());
			_mesh->_immutable_r_indexes.resize(_buffer.points_r().size());
			std::iota(_mesh->_immutable_r_indexes.begin(), _mesh->_immutable_r_indexes.end(), 0);
			_mesh->_immutable_z.resize(_buffer.points_z().size());
			_mesh->_immutable_z_indexes.resize(_buffer.points_z().size());
			std::iota(_mesh->_immutable_z_indexes.begin(), _mesh->_immutable_z_indexes.end(), 0); 
			generate_points();
			generate_elements();
			generate_borders();
			return _mesh;
		}
		catch (const std::exception& ex) {
			lgr->write_alert_message(ex.what());
		}
	}
};