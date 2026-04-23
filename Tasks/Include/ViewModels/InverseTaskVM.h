#pragma once

#include <vector>
#include <string>
#include "TasksImport.h"

class TASKS_API InverseTaskVM {
private:
    std::string _task_type;
    double _physical_parameter;
    std::vector<size_t> _geometric_parameters;

    InverseTaskVM(const std::string& task_type,
                  double physical_parameter,
                  const std::vector<size_t>& geometric_parameters) :
        _task_type(task_type), _physical_parameter(physical_parameter), _geometric_parameters(geometric_parameters) {}

public:
    ~InverseTaskVM() {};
    static auto create(const std::string& task_type,
                       double physical_parameter,
                       const std::vector<size_t>& geometric_parameters) -> InverseTaskVM;

    inline auto task_type() const noexcept -> std::string { return _task_type; }
    inline auto physical_parameter() const noexcept -> double { return _physical_parameter; }
    inline auto geometric_parameters() const noexcept -> std::vector<size_t> { return _geometric_parameters; }
};

