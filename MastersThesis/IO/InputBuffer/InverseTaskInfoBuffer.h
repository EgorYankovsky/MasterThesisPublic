#pragma once

#include "..\..\ParametersHeader.h"

class InverseTaskInfoBuffer {
private:
    InverseTaskType _task_type = InverseTaskType::NotDeclared;
public:
    inline InverseTaskType get_task_type() const { return _task_type; }

    InverseTaskInfoBuffer() {};
    InverseTaskInfoBuffer(InverseTaskType task_type) : _task_type(task_type) {};
    ~InverseTaskInfoBuffer() {};
};