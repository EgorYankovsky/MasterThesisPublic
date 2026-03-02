#pragma once
#include "pch.h"
#include "Meshes.h"

namespace IO {
	const std::string _default_meshes_path = "..\\..\\Data\\Output\\Meshes\\Default\\";
	const std::string _default_meshes_path1 = "..\\Data\\Output\\Meshes\\Default\\";
	const std::string _default_solution_path = "..\\..\\Data\\Output\\Solution\\Default\\";
	const std::string _default_measures_path = "..\\..\\Data\\Output\\Measures\\Default\\";

	MESHES_API void write_mesh(std::shared_ptr<ISpaceMesh>, const std::string&);
	MESHES_API void write_mesh(std::shared_ptr<ISpaceMesh> mesh);
}