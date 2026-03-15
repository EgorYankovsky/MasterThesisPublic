#pragma once

#include <vector>
#include <array>

#include "IOImport.h"


/*
* [0] -> x
* [1] -> y
* [2] -> z
* [3] -> radius
*/
using receiver = std::array<double, 4>;

class IO_API ReceiversBuffer {
private:
    std::vector<receiver> _receivers;

    ReceiversBuffer(const std::vector<receiver>& receivers) : _receivers(receivers) {}

public:
    ~ReceiversBuffer() {};
    static auto create(const std::vector<receiver>& receivers) -> ReceiversBuffer;
    inline auto receivers() const noexcept -> std::vector<receiver> { return _receivers; }
    inline auto receivers_amount() const noexcept -> size_t { return _receivers.size(); }
};