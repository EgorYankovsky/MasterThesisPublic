#pragma once
#include <string>

#include "IOImport.h"


namespace IO {
	auto write_weghts();
	auto write_weghts(const std::string&);
	
	auto write_measures();
	auto write_measures(const std::string&);
}