#pragma once

#include <vector>
#include "IOImport.h"

enum InverseTaskTypeIO {
    Geometry,
    Physical,
    NotDeclared
};

class IO_API InverseTaskBuffer {
private:
    InverseTaskTypeIO _task_type;
    std::vector<double> _physical_parameters;
    std::vector<double> _geometric_parameters;

    InverseTaskBuffer(const InverseTaskTypeIO& task_type,
                      const std::vector<double>& physical_parameters,
                      const std::vector<double>& geometric_parameters) :
        _task_type(task_type), _physical_parameters(physical_parameters), _geometric_parameters(geometric_parameters) {}

public:
    ~InverseTaskBuffer() {};
    static auto create(const InverseTaskTypeIO& task_type,
                       const std::vector<double>& physical_parameters,
                       const std::vector<double>& geometric_parameters) -> InverseTaskBuffer;

    inline auto task_type() const noexcept -> InverseTaskTypeIO { return _task_type; }
    inline auto physical_parameters() const noexcept -> std::vector<double> { return _physical_parameters; }
    inline auto geometric_parameters() const noexcept -> std::vector<double> { return _geometric_parameters; }
};

