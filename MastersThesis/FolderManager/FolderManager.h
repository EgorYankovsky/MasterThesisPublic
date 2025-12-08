#pragma once

#include <string>
#include <filesystem>
#include <cstdio>

#include <LoggersHeader.h>
//#include "..\Logger\FileLogger.h"

class FolderManager {
private:
	static std::string _output_path;
	static std::string _interim_path;
	static std::string _entire_field_mesh_path;
	static std::string _entire_field_solution_path;
	static void clear_folder(std::filesystem::path path);
public:
	static bool is_2D_solution_exists();
	static bool is_2D_mesh_exists();
	static size_t get_3D_solutions_amount();
	static size_t get_3D_meshes_amount();
	static void clear_output_folder() { clear_folder(_output_path); };
	static void clear_interim_folder() { clear_folder(_interim_path); };
	~FolderManager() = delete;
};