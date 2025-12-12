#pragma once
#include "pch.h"

struct Edge {
	size_t p1_index;
	size_t p2_index;
	Edge() : p1_index(0), p2_index(0) {}
	Edge(size_t p1_index, size_t p2_index) {
		this->p1_index = p1_index;
		this->p2_index = p2_index;
	}
	~Edge() {}
};