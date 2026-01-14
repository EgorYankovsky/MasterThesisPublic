#pragma once

#include <vector>
#include <cmath>
#include <array>

#include "MeshImport.h"

class TimeMeshGenerator;

class MESHES_API TimeMesh {
private:
	uint8_t _time_basis = 0;
	std::vector<double_t> _times{};
public:
	TimeMesh() {}
	~TimeMesh() {}

	inline auto time_basis() const noexcept -> uint8_t { return _time_basis; }
	inline auto times() const noexcept -> const std::vector<double_t>& { return _times; }
	
	auto get_indexes(const double_t& time) const -> const std::array<size_t, 3>&;

	friend class TimeMeshGenerator;
};