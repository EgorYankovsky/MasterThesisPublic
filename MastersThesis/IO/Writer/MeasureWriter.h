#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <iomanip>

#include "..\..\Logger\FileLogger.h"

class MeasureWriter {
private:
	static std::string _path_to_write_E;
	static std::string _path_to_write_EMF;
	static std::string _path_to_write_B;
	static std::string _path_to_write_H;
	void write(std::vector<std::vector<double_t>>* measures, std::string path);
public:

	inline void write_E(std::vector<std::vector<double_t>>* measures) { write(measures, _path_to_write_E); }
	inline void write_EMF(std::vector<std::vector<double_t>>* measures) { write(measures, _path_to_write_EMF); }
	inline void write_B(std::vector<std::vector<double_t>>* measures) { write(measures, _path_to_write_B); }
	inline void write_H(std::vector<std::vector<double_t>>* measures) { write(measures, _path_to_write_H); }

	~MeasureWriter() = delete;
};
