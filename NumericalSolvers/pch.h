#ifndef PCH_H
#define PCH_H

// For .dll compilation
#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <vector>
#include <memory>
#include <functional>
#include <set>
#include <thread>
#include <iomanip>
#include <omp.h>
#include <chrono>

// User's libs.

#include <Solvers.h>
#include <MathematicalObjects.h>
#include <MeshHeader.h>
#include <LoggersHeader.h>
#endif