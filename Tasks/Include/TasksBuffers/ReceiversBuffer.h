#pragma once

#include <cmath>
#include <vector>
#include <array>

#include "TasksImport.h"

// [0] -> center x position
// [1] -> center y position
// [2] -> radius
using receiver = std::array<double_t, 3>;

class ReceiversBuffer {
private:
	std::vector<receiver> _receivers;
public:
	ReceiversBuffer() : _receivers({}) {}
	ReceiversBuffer(const std::vector<receiver>& receivers) : 
					_receivers(receivers) {}
	~ReceiversBuffer() {}

	inline auto receivers_amount() const -> size_t { return _receivers.size(); }
	inline auto receivers() const -> const std::vector<receiver>& { return _receivers; }
};