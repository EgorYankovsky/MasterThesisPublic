#pragma once
#include "pch.h"
#include "../IMeshGenerator.h"

//template <typename T>
//class CurvedCartesian3DMeshGenerator final : public IMeshGenerator<T> {
class CurvedCartesian3DMeshGenerator final : public IMeshGenerator {
private:
	void generate_points() override;
	void generate_elements() override;
	void generate_edges() override;
	void generate_borders() override;
public:
	CurvedCartesian3DMeshGenerator() {};
	~CurvedCartesian3DMeshGenerator() {};
	auto generate() -> std::shared_ptr<IMesh> override;
};