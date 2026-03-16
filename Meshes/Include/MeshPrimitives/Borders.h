#pragma once
#include <array>

struct IBorder {
	virtual ~IBorder() = default;
};

struct Border2D : public IBorder {
	size_t border_type;
	size_t formula_num;
	size_t p1_index;
	size_t p2_index;
	Border2D() : border_type(0), formula_num(0), p1_index(0), p2_index(0) {}
	Border2D(size_t border_type, size_t formula_num, size_t index1, size_t index2) : 
		p1_index(index1), p2_index(index2) {
		this->border_type = border_type;
		this->formula_num = formula_num;
	}
	~Border2D() {}
};

struct Border3D : public IBorder {
	size_t element_index;
	size_t border_type;
	size_t formula_num;
	std::array<size_t, 4> surface_indexes;
	Border3D() : surface_indexes({}), border_type(0), formula_num(0), element_index(0) {}
	Border3D(const size_t& border_type
		   , const size_t& formula_num
		   , const std::array<size_t, 4>& indexes) : surface_indexes(indexes) {
		this->border_type = border_type;
		this->formula_num = formula_num;
		element_index = -1;
	}
	
	Border3D(const size_t& border_type
		   , const size_t& formula_num
		   , const size_t& element_index
		   , const std::array<size_t, 4>& indexes) : surface_indexes(indexes) {
		this->border_type = border_type;
		this->formula_num = formula_num;
		this->element_index = element_index;
	}
	~Border3D() {}
};