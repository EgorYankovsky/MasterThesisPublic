#include "pch.h"
#include "Include/Meshes/TimeMesh.h"

auto 
TimeMesh::get_indexes(const double_t& time) const -> const std::array<size_t, 3>& {
	if (_time_basis != 2) throw std::exception("TimeMesh::get_indexes: can't handle with time basis not equal to 2.");

	if (time < _times.front() ||
		_times.back() < time) throw std::exception("TimeMesh::get_indexes: Value out of array values");

	decltype(auto) max_iters = _times.size();
	size_t iter(0);
	size_t l = 0, r = max_iters - 1, c = l + (r - l) / 2;
	while (iter < max_iters) {
		if (_times[l] <= time && time <= _times[c]) r = c;
		else if (_times[c] <= time && time <= _times[r]) l = c;
		c = l + (r - l) / 2;
		if (c == l) {
			if (l == 0) return std::array<size_t, 3> {0, 1, 2 };
			else if (l == _times.size() - 1) return std::array<size_t, 3> { l - 2, l - 1, l};
			else return std::array<size_t, 3> {l - 1, l, l + 1};
		}
		iter++;
	}
	throw std::exception("Binary search failed.");
}
