#pragma once

#include <cmath>
#include <vector>
#include <array>

#include "TasksImport.h"

// [0] -> center x position
// [1] -> center y position
// [2] -> radius
using receiver = std::array<double_t, 3>;

/*
* ----------------------------
*			Example:
* ----------------------------
*
*[Receivers amount] 100
*0.000000E+000 0.000000E+000 5.000000E+000
*1.000000E+001 0.000000E+000 5.000000E+000
*2.000000E+001 0.000000E+000 5.000000E+000
*3.000000E+001 0.000000E+000 5.000000E+000
*4.000000E+001 0.000000E+000 5.000000E+000
*5.000000E+001 0.000000E+000 5.000000E+000
* ........................................
*6.000000E+001 1.000000E+002 5.000000E+000
*7.000000E+001 1.000000E+002 5.000000E+000
*8.000000E+001 1.000000E+002 5.000000E+000
*9.000000E+001 1.000000E+002 5.000000E+000
*1.000000E+002 1.000000E+002 5.000000E+000
*/

class ReceiversBuffer {
private:
	size_t _receivers_amount;
	std::vector<receiver> _receivers;
public:
	ReceiversBuffer() : _receivers_amount(0), _receivers({}) {}
	ReceiversBuffer(size_t receivers_amount
				  , const std::vector<receiver>& receivers) : 
					_receivers_amount(receivers_amount)
				  , _receivers(receivers) {}
	~ReceiversBuffer() {}

	inline auto receivers_amount() const -> size_t { return _receivers_amount; }
	inline auto receivers() const -> const std::vector<receiver>& { return _receivers; }
};