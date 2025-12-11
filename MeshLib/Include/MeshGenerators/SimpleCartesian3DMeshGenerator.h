#pragma once
#include "pch.h"
#include "../IMeshGenerator.h"

//template <typename T>
//class SimpleCartesian3DMeshGenerator final : public IMeshGenerator<T> {
class SimpleCartesian3DMeshGenerator final : public IMeshGenerator {
private:
	void generate_points() override;
	void generate_elements() override;
	void generate_edges() override;
	void generate_borders() override;
public:
	SimpleCartesian3DMeshGenerator() {};
	~SimpleCartesian3DMeshGenerator() {};
	auto generate() -> std::shared_ptr<IMesh> override;
};