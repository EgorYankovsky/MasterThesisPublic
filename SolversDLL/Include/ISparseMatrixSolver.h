#pragma once
#include "pch.h"

#define SOLVERSDLL_EXPORTS
#ifdef SOLVERSDLL_EXPORTS
#define SOLVERSDLL_API __declspec(dllexport)
#else
#define SOLVERSDLL_API __declspec(dllimport)
#endif

class SOLVERSDLL_API ISparseMatrixSolver {
protected:
	double_t _eps = 1E-15;
	uint32_t _max_iter = 10'000;
public:
	virtual ~ISparseMatrixSolver() = default;

	virtual auto solve(SparseMatrix&
					 , Vector&) -> Vector = 0;

	inline virtual void change_eps(const double_t& eps) noexcept { _eps = eps; }
	inline virtual void change_max_iter(const uint32_t& max_iter) noexcept { _max_iter = max_iter; }

	static auto create_mcg() -> std::shared_ptr<ISparseMatrixSolver>;
	static auto create_los() -> std::shared_ptr<ISparseMatrixSolver>;
	static auto create_cholesky_los() -> std::shared_ptr<ISparseMatrixSolver>;
	static auto create_lulos() -> std::shared_ptr<ISparseMatrixSolver>;
	static auto create_pardiso_solver() -> std::shared_ptr<ISparseMatrixSolver>;
};