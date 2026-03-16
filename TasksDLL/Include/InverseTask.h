#pragma once

#include "TasksImport.h"
#include "Include/TasksBuffers.h"
#include "Include/ViewModels.h"


class TASKS_API InverseTask {
private:
	InverseTaskBuffer _task_buffer;
public:
	InverseTask(const InverseTaskVM&);
	~InverseTask() {};
	void solve(const DirectTaskVM&
			 , const EntireFieldVM&
			 , const CurvedAnomalyFieldVM&
			 , const TimeMeshVM&
			 , const ReceiversVM&
			 , const CurvedAnomalyFieldVM&);
};