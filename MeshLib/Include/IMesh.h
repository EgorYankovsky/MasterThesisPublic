#pragma once
#include "pch.h"
#include "MeshPrimitives.h"
#include "MeshBuffers.h"
#include "IMeshElement.h"

#define MESHES_EXPORTS
#ifdef MESHES_EXPORTS
#define MESHES_API __declspec(dllexport)
#else
#define MESHES_API __declspec(dllimport)
#endif

using writable_field = std::vector<std::pair<std::vector<size_t>, std::array<double_t, 3>>>;

static auto
binary_search_interval(const double_t& value
					 , const std::vector<double_t>& array) -> size_t {
	if (value < array.front() ||
		array.back() < value) throw std::exception("Value out of array values");

	decltype(auto) max_iters = array.size();
	size_t iter(0);
	size_t l = 0, r = max_iters - 1, c = l + (r - l) / 2;
	while (iter < max_iters) {
		if (array[l] <= value && value <= array[c]) r = c;
		else if (array[c] <= value && value <= array[r]) l = c;
		c = l + (r - l) / 2;
		if (c == l) return l;
		iter++;
	}
	throw std::exception("Binary search failed.");
}

class MESHES_API IMesh {
public:
	virtual ~IMesh() = default;

	// Points getters.

	virtual auto points() const -> const std::vector<std::shared_ptr<IPoint>>& = 0;
	virtual auto point(size_t index) const -> std::shared_ptr<IPoint> = 0;
	virtual auto points_to_write() const -> const std::vector<std::vector<double_t>> = 0;

	// Elements getters.

	virtual auto elements_indexes() const -> const std::vector<std::vector<size_t>>& = 0;
	virtual auto element_indexes(size_t index) const -> const std::vector<size_t>& = 0;
	virtual auto elements() const -> const std::vector<std::shared_ptr<IMeshElement>>& = 0;
	virtual auto element(size_t index) const -> std::shared_ptr<IMeshElement> = 0;
	virtual auto elements_to_write() const -> const writable_field = 0;

	// Borders getters.

	virtual auto borders() const -> const std::vector<std::shared_ptr<IBorder>>& = 0;
	virtual auto border(size_t index) const -> std::shared_ptr<IBorder> = 0;
	virtual auto borders_to_write() const -> const std::vector<std::vector<size_t>> = 0;

	// Edges getters.

	virtual auto edges() const -> const std::vector<Edge>& = 0;
	virtual auto edge(size_t index) const -> const Edge& = 0;
	virtual auto edges_to_write() const -> const std::vector<std::vector<size_t>> = 0;

	// For field separation scheme.

	virtual auto get_points_indexes(std::shared_ptr<IPoint>) const -> const std::vector<size_t>& = 0;
	virtual auto get_sigma_at(std::shared_ptr<IPoint>) const -> double_t = 0;
};