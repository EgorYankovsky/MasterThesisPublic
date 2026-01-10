#pragma once

#ifdef TASKS_EXPORTS
#define TASKS_API __declspec(dllexport)
#else
#define TASKS_API __declspec(dllimport)
#endif