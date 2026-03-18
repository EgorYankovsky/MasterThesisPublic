#pragma once

#include <cmath>
#include <vector>
#include <string>

#include "MeshImport.h"

enum TimeScheme {
	NotStated,
	Explicit,
	Implicit,
	Krank_Nicholson
};

class MESHES_API TimeBuffer final {
private:
	std::vector<double> _times;
	std::vector<std::pair<size_t, double>> _times_delimeters;
	TimeScheme _time_scheme;
	uint8_t _time_basis;

	TimeBuffer(const std::vector<double> times
			 , const std::vector<std::pair<size_t, double>> times_delimeters
			 , TimeScheme time_scheme
			 , uint8_t time_basis) : _times(times), _times_delimeters(times_delimeters),
			 _time_scheme(time_scheme), _time_basis(time_basis) { }
public:
	TimeBuffer() : _times({}), _times_delimeters({}),
				   _time_scheme(TimeScheme::NotStated), _time_basis(0) { }

	static auto create(std::vector<double> times
					 , std::vector<std::pair<size_t, double>> times_delimeters
					 , std::string s_time_scheme
					 , uint8_t time_basis) -> TimeBuffer {
		TimeScheme ts;
		if (s_time_scheme == "Explicit" || s_time_scheme == "explicit") ts = TimeScheme::Explicit;
		else if (s_time_scheme == "Krank_Nicholson" || s_time_scheme == "krank_Nicholson") ts = TimeScheme::Krank_Nicholson;
		else if (s_time_scheme == "Implicit" || s_time_scheme == "implicit") ts = TimeScheme::Implicit;
		else throw std::exception("Unexpected time scheme value.");
		return TimeBuffer(times, times_delimeters, ts, time_basis);
	}
	~TimeBuffer() { }

	auto times() const noexcept -> const std::vector<double>& { return _times; }
	auto times_delimeters() const noexcept -> const std::vector<std::pair<size_t, double>>& { return _times_delimeters; }
	auto time_scheme() const noexcept -> TimeScheme { return _time_scheme; }
	auto time_basis() const noexcept -> uint8_t { return _time_basis; }
};