#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

#include <LoggersHeader.h>
//#include "..\..\Logger\FileLogger.h"

class MeasureWriter {
private:
	static std::string _path_to_write_E;
	static std::string _path_to_write_EMF;
	static std::string _path_to_write_B;
	static std::string _path_to_write_H;
	void static write(std::vector<std::vector<double_t>>* measures, std::string path);
public:

	inline static void write_E(std::vector<std::vector<double_t>>* measures) { write(measures, _path_to_write_E); }
	inline static void write_EMF(std::vector<std::vector<double_t>>* measures) { write(measures, _path_to_write_EMF); }
	inline static void write_B(std::vector<std::vector<double_t>>* measures) { write(measures, _path_to_write_B); }
	inline static void write_H(std::vector<std::vector<double_t>>* measures) { write(measures, _path_to_write_H); }

	~MeasureWriter() = delete;
};
