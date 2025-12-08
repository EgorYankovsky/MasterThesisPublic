#pragma once

#include <filesystem>
#include <vector>

#include <LoggersHeader.h>

#include "../../Mathematical objects/GlobalVector.h"
//#include "../../Logger/FileLogger.h"

class SolutionWriter {
private:
	static std::string _2D_solution_path;
	static std::string _3D_solution_path;
	void static write(std::vector<GlobalVector>* solutions, std::string path);	
public:
	inline static void write_2D(std::vector<GlobalVector>* solutions) { write(solutions, _2D_solution_path); }
	inline static void write_3D(std::vector<GlobalVector>* solutions) { write(solutions, _3D_solution_path); }
	~SolutionWriter() = delete;
};