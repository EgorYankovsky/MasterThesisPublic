#pragma once
#include "pch.h"
#include "../MeshPrimitives.h"
#include "../MeshBuffers.h"
#include "../IMeshElement.h"

class IMesh {
public:
	virtual ~IMesh() = default;

	virtual auto element_type() const -> std::shared_ptr<IMeshElement> = 0;

	virtual auto points() -> const std::vector<std::shared_ptr<IPoint>>& = 0;
	virtual auto point(size_t index) -> std::shared_ptr<const IPoint> = 0;

	virtual auto elements_indexes() -> const std::vector<std::vector<size_t>>& = 0;
	virtual auto element_indexes(size_t index) -> const std::vector<size_t>& = 0;

	virtual auto borders() -> const std::vector<std::shared_ptr<IBorder>>& = 0;
	virtual auto border(size_t index) -> std::shared_ptr<const IBorder> = 0;

	virtual auto edges() -> const std::vector<Edge>& = 0;
	virtual auto edge(size_t index) -> const Edge& = 0;
};