#pragma once

#include <cmath>
#include <vector>

#include "MeshImport.h"

enum TimeScheme {
	NotStated,
	Explicit,
	Implicit,
	Krank_Nicholson
};

class MESHES_API TimeBuffer final {
private:
	std::vector<double_t> _times;
	std::vector<std::pair<size_t, double_t>> _times_delimeters;
	TimeScheme _time_scheme;
	uint8_t _time_basis;
public:
	TimeBuffer() : _times({}), _times_delimeters({}),
				   _time_scheme(TimeScheme::NotStated), _time_basis(0) { }

	TimeBuffer(const std::vector<double_t> times
			 , const std::vector<std::pair<size_t, double_t>> times_delimeters
			 , TimeScheme time_scheme
			 , uint8_t time_basis) : _times(times), _times_delimeters(times_delimeters),
				_time_scheme(time_scheme), _time_basis(time_basis) { }
	~TimeBuffer() { }

	auto times() const noexcept -> const std::vector<double_t>& { return _times; }
	auto times_delimeters() const noexcept -> const std::vector<std::pair<size_t, double_t>>& { return _times_delimeters; }
	auto time_scheme() const noexcept -> TimeScheme { return _time_scheme; }
	auto time_basis() const noexcept -> uint8_t { return _time_basis; }
};