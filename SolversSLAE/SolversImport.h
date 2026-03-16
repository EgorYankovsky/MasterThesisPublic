#pragma once

#ifdef SOLVERS_EXPORTS
#define SOLVERS_API __declspec(dllexport)
#else
#define SOLVERS_API __declspec(dllimport)
#endif
