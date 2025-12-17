#pragma once
#include "pch.h"
#include "../MeshPrimitives.h"
#include "../MeshBuffers.h"
#include "../IMeshElement.h"

class IMesh {
public:
	virtual ~IMesh() = default;

	virtual auto element_type() const -> std::shared_ptr<IMeshElement> = 0;

	virtual auto points() const -> const std::vector<std::shared_ptr<IPoint>>& = 0;
	virtual auto point(size_t index) const -> std::shared_ptr<IPoint> = 0;
	virtual auto points_to_write() const -> const std::vector<std::vector<double_t>> = 0;

	virtual auto elements_indexes() const -> const std::vector<std::vector<size_t>>& = 0;
	virtual auto element_indexes(size_t index) const -> const std::vector<size_t>& = 0;
	virtual auto elements_to_write() const -> const std::vector<std::pair<std::vector<size_t>, std::array<double_t, 3>>> = 0;

	virtual auto borders() const -> const std::vector<std::shared_ptr<IBorder>>& = 0;
	virtual auto border(size_t index) const -> std::shared_ptr<IBorder> = 0;
	virtual auto borders_to_write() const -> const std::vector<std::vector<size_t>> = 0;

	virtual auto edges() const -> const std::vector<Edge>& = 0;
	virtual auto edge(size_t index) const -> const Edge& = 0;
	virtual auto edges_to_write() const -> const std::vector<std::vector<size_t>> = 0;
};