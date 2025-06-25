#pragma once

#include "..\..\ParametersHeader.h"

class InverseTaskInfoBuffer {
private:
    InverseTaskType _task_type = InverseTaskType::NotDeclared;
    std::vector<double_t> _physical_parameters;
    std::vector<double_t> _geometric_parameters;
public:
    inline InverseTaskType get_task_type() const { return _task_type; }
    inline std::vector<double_t> get_physical_parameters() const { return _physical_parameters; }
    inline std::vector<double_t> get_geometric_parameters() const { return _geometric_parameters; }

    InverseTaskInfoBuffer() {};
    InverseTaskInfoBuffer(InverseTaskType task_type, std::vector<double_t> physical_parameters, std::vector<double_t> geometric_parameters) : 
                          _task_type(task_type), _physical_parameters(physical_parameters), _geometric_parameters(geometric_parameters) {};
    ~InverseTaskInfoBuffer() {};
};