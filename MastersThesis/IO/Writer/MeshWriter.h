#pragma once

#include <string>
#include <filesystem>
#include <sstream>

#include <LoggersHeader.h>

#include "..\..\Mesh\Meshes\GeneralMeshesHeader.h"
//#include "..\..\Logger\FileLogger.h"

class MeshWriter {
private:
	static std::string output_path_2D_mesh;
	static std::string output_path_3D_mesh;
	static std::string output_path_time_mesh;
public:
	static void write_2D_mesh(const CylindricalMesh* mesh);
	static void write_3D_mesh(const CartesianMesh* mesh, size_t anomaly_num);
	static void write_time_mesh(const TimeMesh* mesh);
	~MeshWriter() = delete;
};
