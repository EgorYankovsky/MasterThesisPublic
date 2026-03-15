#pragma once
#include <string>

#include "IOImport.h"
#include "Include/Buffers.h"

namespace IO {
	auto read_entire_field();
	auto read_entire_field(const std::string&);

	auto read_anomaly_field();
	auto read_anomaly_field(const std::string&);

	auto read_time();
	auto read_time(const std::string&);

	auto read_direct_task_info();
	auto read_direct_task_info(const std::string&);

	auto read_inverse_task_info();
	auto read_inverse_task_info(const std::string&);

	auto read_receivers();
	auto read_receivers(const std::string&);
}