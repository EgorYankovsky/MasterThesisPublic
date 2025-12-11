#pragma once
#include "pch.h"
#include "Meshes.h"

//template <typename T>
class IMeshGenerator {
private:
	virtual void generate_points() = 0;
	virtual void generate_elements() = 0;
	virtual void generate_edges() = 0;
	virtual void generate_borders() = 0;
public:
	~IMeshGenerator() = default;
	//virtual auto generate() const -> std::shared_ptr<Mesh<T>> = 0;
	virtual auto generate() -> std::shared_ptr<IMesh> = 0;
};