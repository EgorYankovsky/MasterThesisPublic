#pragma once
#include "../IWriter.h"
#include <MeshHeader.h>

class MeshWriter final : public IWriter {
private:
	std::string _path_to_write;
	const std::string _default_path = "..\\..\\Data\\Output\\Meshes\\Default\\";
	std::shared_ptr<IMesh> _mesh;
	MeshWriter() : _mesh(nullptr_t()) {}
	MeshWriter(std::shared_ptr<IMesh> mesh) : _mesh(mesh) {}
public:
	~MeshWriter() {};
	static auto create(std::shared_ptr<IMesh> mesh) -> std::shared_ptr<MeshWriter> {
		decltype(auto) a = std::shared_ptr<MeshWriter>(new MeshWriter(mesh));
		if (mesh == nullptr_t()) return std::shared_ptr<MeshWriter>();
		return a;
	}

	inline void write() const override { write(_default_path); }
	void write(const std::string&) const override;
};