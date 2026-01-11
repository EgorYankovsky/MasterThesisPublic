#pragma once

#include <string>

#include "TasksImport.h"
#include "Include/TasksBuffers.h"

namespace TasksIO {
	const std::string _default_direct_task_info_path = "";
	const std::string _default_inverse_task_info_path = "";
	const std::string _default_receivers_info_path = "..\\Data\\Input\\Receivers.txt";
	const std::string _command_name = "powershell.exe -ExecutionPolicy Bypass -File";
	const std::string _pws_script_location = "..\\Data\\Input\\ReceiversGenerator.ps1";
	
	auto TASKS_API read_direct_task_info(const std::string&)->DirectTaskBuffer;
	[[deprecated]] auto TASKS_API read_inverse_task_info(const std::string&) -> InverseTaskBuffer;
	auto TASKS_API read_receivers_info(const std::string&) -> ReceiversBuffer;

	auto TASKS_API read_direct_task_info()->DirectTaskBuffer;
	[[deprecated]] auto TASKS_API read_inverse_task_info()->InverseTaskBuffer;
	auto TASKS_API read_receivers_info() -> ReceiversBuffer;
}