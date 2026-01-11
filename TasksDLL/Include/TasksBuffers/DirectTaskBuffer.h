#pragma once

#include <cmath>

/*
* ----------------------------
*			Example:
* ----------------------------
*[Amount of additional layers] 1
*[Electric current density] 100.0
*[Radius of the induction loop] 20.0
*/


class DirectTaskBuffer {
private:
	size_t _amount_of_additional_layers;
	double_t _electric_current_density;
	double_t _induction_loop_radius;
public:
	DirectTaskBuffer() : _amount_of_additional_layers(0)
					   , _electric_current_density(0.0)
					   , _induction_loop_radius(0.0) { }
	
	DirectTaskBuffer(size_t amount_of_additional_layers
				   , double_t electric_current_density
				   , double_t induction_loop_radius) : 
						 _amount_of_additional_layers(amount_of_additional_layers)
					   , _electric_current_density(electric_current_density)
					   , _induction_loop_radius(induction_loop_radius) { }
	
	~DirectTaskBuffer() { }

	inline auto amount_of_additional_layers() const -> size_t { return _amount_of_additional_layers; }
	inline auto electric_current_density() const -> double_t { return _electric_current_density; }
	inline auto induction_loop_radius() const -> double_t { return _induction_loop_radius; }
};