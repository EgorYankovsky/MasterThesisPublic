#include "pch.h"
#include "Include/MeshReaders.h"

auto
IO::read_cylindrical_mesh(const std::string&) -> SimpleCylindrical2DBuffer {
	return SimpleCylindrical2DBuffer();
}

auto
IO::read_simple_cartesian_mesh(const std::string&) -> SimpleCartesian3DBuffer {
	return SimpleCartesian3DBuffer();
}

auto
IO::read_curved_cartesian_mesh(const std::string&) -> CurvedCartesian3DBuffer {
	return CurvedCartesian3DBuffer();
}

auto 
IO::read_cylindrical_mesh() -> SimpleCylindrical2DBuffer {
	return SimpleCylindrical2DBuffer();
}

auto 
IO::read_simple_cartesian_mesh() -> SimpleCartesian3DBuffer {
	return SimpleCartesian3DBuffer();
}

auto 
IO::read_curved_cartesian_mesh() -> CurvedCartesian3DBuffer {
	return CurvedCartesian3DBuffer();
}