#pragma once
#include <string>

#include <MeshHeader.h>
#include <FiniteMethods.h>

#include "IOImport.h"

namespace IO {

	const std::string _points = "points.txt";
	const std::string _elements = "elements.txt";
	const std::string _borders = "borders.txt";
	const std::string _edges = "edges.txt";

	IO_API void write_mesh(std::shared_ptr<ISpaceMesh>, const std::string&);
	
	IO_API void write_weghts(std::shared_ptr<INumericalMethod>, const std::string&);
	
	IO_API void write_measures(const std::vector<std::vector<std::array<double, 5>>>&, 
							   const std::string&);
}