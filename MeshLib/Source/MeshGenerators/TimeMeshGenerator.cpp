#include "pch.h"
#include "Include/MeshGenerators/TimeMeshGenerator.h"

auto 
TimeMeshGenerator::generate_nodes_t() -> std::vector<double_t> {
	std::vector<double_t> t{};
	for (size_t i(0); i < _buffer.times().size() - 1; ++i) {
		decltype(auto) n = _buffer.times_delimeters()[i].first;
		decltype(auto) k = _buffer.times_delimeters()[i].second;
		decltype(auto) t0_i = _buffer.times()[i];
		decltype(auto) t1_i = _buffer.times()[i + 1];

		double_t delimeter(0.0);
		for (size_t ii(0); ii < n; ++ii) delimeter += pow(k, ii);
		auto deltT = (t1_i - t0_i) / delimeter;

		double_t sum(0.0);
		for (size_t ii(0); ii < n; ++ii) {
			t.push_back(t0_i + deltT * sum);
			sum += pow(k, ii);
		}
	}
	t.push_back(_buffer.times().back());
	return t;
}

auto
TimeMeshGenerator::generate() -> std::shared_ptr<TimeMesh> {
	_mesh->_time_basis = _buffer.time_basis();
	_mesh->_times = generate_nodes_t();
	return _mesh;
}