#pragma once
//#include "MeshPrimitives.h"
#include "../MeshBuffers.h"
#include "IMeshElement.h"

#include <iostream>

using writable_field = std::vector<std::pair<std::vector<size_t>, std::array<double, 3>>>;

static auto
binary_search_interval(const double& value
					 , const std::vector<double>& array) -> size_t {
	if (abs((value - array.front()) / array.front()) <= 1e-10)  return 0;
	if (abs((value - array.back()) / array.back()) <= 1e-10) return array.size() - 2;
	
	if (value < array.front() ||
		array.back() < value) {
		std::cout << value << std::endl;
		std::cout << value - array.front() << std::endl;
		std::cout << array.front() << std::endl;
		std::cout << array.back() << std::endl;
		throw std::exception("Value out of array values");
	}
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

class ISpaceMesh {
public:
	virtual ~ISpaceMesh() = default;

	// Points getters.

	virtual auto points() const -> const std::vector<std::shared_ptr<IPoint>>& = 0;
	virtual auto point(size_t index) const -> std::shared_ptr<IPoint> = 0;
	virtual auto points_to_write() const -> const std::vector<std::vector<double>> = 0;

	// Elements getters.

	virtual auto elements_indexes() const -> const std::vector<std::vector<size_t>>& = 0;
	virtual auto element_indexes(size_t index) const -> const std::vector<size_t>& = 0;
	virtual auto elements() const -> const std::vector<std::shared_ptr<MeshElements::IMeshElement>>& = 0;
	virtual auto element(size_t index) const -> std::shared_ptr<MeshElements::IMeshElement> = 0;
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
	virtual auto get_points_indexes(const double&, const double&, const double&) const -> const std::vector<size_t>& = 0;
	virtual auto get_edges_indexes(std::shared_ptr<IPoint>) const -> const std::vector<size_t>& = 0;
	virtual auto get_sigma_at(std::shared_ptr<IPoint>) const -> double = 0;
	virtual auto get_sigma_at(const double&, const double&, const double&) const -> double = 0;
	virtual auto get_element_at(std::shared_ptr<IPoint>) const -> std::shared_ptr<MeshElements::IMeshElement> = 0;
};