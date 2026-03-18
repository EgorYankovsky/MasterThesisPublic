#pragma once

#include <vector>
#include <string>
#include <array>

#include "TasksImport.h"

/*
* first -> delimeters amount
* second -> delimeters coefficient
*/
using delimeters_info = std::pair<size_t, double>;

class TASKS_API TimeMeshVM {
private:
	std::vector<double> _t;
	std::vector<delimeters_info> _delims_t;

	std::string _time_scheme;
	int8_t _time_basis;
	
	TimeMeshVM(const std::vector<double>& t, const std::vector<delimeters_info>& delims_t
			 , const std::string& time_scheme, const int8_t& time_basis) :
				_t(t), _delims_t(delims_t), _time_scheme(time_scheme), _time_basis(time_basis) {}

public:
	~TimeMeshVM() {};
	static auto create(const std::vector<double>& t, const std::vector<delimeters_info>& delims_t
					 , const std::string& time_scheme, const int8_t& time_basis) -> TimeMeshVM;

	inline auto t() const noexcept -> std::vector<double> { return _t; }
	auto delims_t() const noexcept -> std::vector<delimeters_info> { return _delims_t; }

	auto time_scheme() const noexcept -> std::string { return _time_scheme; }
	auto time_basis() const noexcept -> int8_t { return _time_basis; }
};