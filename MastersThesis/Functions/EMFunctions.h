#pragma once

#include <variant>

#include "..\Tasks\DirectTask.h"

namespace EMFunctions {
	inline static std::variant<double_t, vector3D> 
	get_A_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector)
	{ return DirectTask::get_A_at(x, y, z, t, return_as_vector); }

	inline static vector3D
	get_A_at_vec(double_t x, double_t y, double_t z, double_t t) { return DirectTask::get_A_at_vec(x, y, z, t); }
	
	inline static vector3D
	get_E_at_vec(double_t x, double_t y, double_t z, double_t t) { return DirectTask::get_E_at_vec(x, y, z, t); }

	inline static std::variant<double_t, vector3D> 
	get_E_at(double_t x, double_t y, double_t z, double_t t, bool return_as_vector)
	{ return DirectTask::get_E_at(x, y, z, t, return_as_vector); }
};

namespace SigmaSelector {
	static std::pair<double_t, bool> 
	select_previous_sigma_at(double_t x, double_t y, double_t z)
	{ return DirectTask::select_previous_sigma_at(x, y, z); }
};