#pragma once

#include <string>
#include "IMesh.h"
#include "MeshBuffers.h"

namespace IO {
	const std::string _default_cylindrical_mesh_path = "..\\..\\Data\\Input\\Meshes\\Default\\";
	const std::string _default_path_anomalies = "..\\..\\Data\\Input\\Meshes\\Default\\Anomalies";
	const std::string _default_simple_cartesian_mesh_path = "..\\..\\Data\\Input\\Meshes\\Default\\";
	const std::string _default_curved_cartesian_mesh_path = "..\\..\\Data\\Input\\Meshes\\Default\\";
	const std::string _default_time_mesh_path = "..\\..\\Data\\Input\\Meshes\\Default\\";

	MESHES_API auto read_cylindrical_mesh(const std::string&) -> SimpleCylindrical2DBuffer;
	MESHES_API auto read_simple_cartesian_mesh(const std::string&) -> SimpleCartesian3DBuffer;
	MESHES_API auto read_curved_cartesian_mesh(const std::string&) -> CurvedCartesian3DBuffer;
	MESHES_API auto read_time_mesh(const std::string&) -> TimeBuffer;
	MESHES_API auto read_cylindrical_mesh() -> SimpleCylindrical2DBuffer;
	MESHES_API auto read_simple_cartesian_mesh() -> SimpleCartesian3DBuffer;
	MESHES_API auto read_curved_cartesian_mesh() -> CurvedCartesian3DBuffer;
	MESHES_API auto read_time_mesh() -> TimeBuffer;
}