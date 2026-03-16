#pragma once

#include <vector>
#include "IOImport.h"

enum InverseTaskType {
    Geometry,
    Physical
};

class IO_API InverseTaskBuffer {
private:
    InverseTaskType _task_type;
    double _physical_parameter;
    std::vector<size_t> _geometric_parameters;

    InverseTaskBuffer(const InverseTaskType& task_type,
                      double physical_parameter,
                      const std::vector<size_t>& geometric_parameters) :
        _task_type(task_type), _physical_parameter(physical_parameter), _geometric_parameters(geometric_parameters) {}

public:
    ~InverseTaskBuffer() {};
    static auto create(const InverseTaskType& task_type,
                       double physical_parameter,
                       const std::vector<size_t>& geometric_parameters) -> InverseTaskBuffer;

    inline auto task_type() const noexcept -> InverseTaskType { return _task_type; }
    inline auto physical_parameter() const noexcept -> double { return _physical_parameter; }
    inline auto geometric_parameters() const noexcept -> std::vector<size_t> { return _geometric_parameters; }
};

