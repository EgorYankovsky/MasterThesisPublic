#pragma once

#ifdef NUMERICAL_SOLVERS_EXPORTS
#define NUMERICAL_SOLVERS_API __declspec(dllexport)
#else
#define NUMERICAL_SOLVERS_API __declspec(dllimport)
#endif