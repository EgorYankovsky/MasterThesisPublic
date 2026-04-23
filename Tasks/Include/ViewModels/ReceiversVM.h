#pragma once

#include <vector>
#include <array>

#include "TasksImport.h"


/*
* [0] -> x
* [1] -> y
* [2] -> radius
*/
using receiver = std::array<double, 3>;

class TASKS_API ReceiversVM {
private:
    std::vector<receiver> _receivers;

    ReceiversVM(const std::vector<receiver>& receivers) : _receivers(receivers) {}

public:
    ~ReceiversVM() {};
    static auto create(const std::vector<receiver>& receivers) -> ReceiversVM;
    inline auto receivers() const noexcept -> std::vector<receiver> { return _receivers; }
    inline auto receivers_amount() const noexcept -> size_t { return _receivers.size(); }
};