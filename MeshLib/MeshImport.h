#pragma once

#ifdef MESHES_EXPORTS
#define MESHES_API __declspec(dllexport)
#else
#define MESHES_API __declspec(dllimport)
#endif
