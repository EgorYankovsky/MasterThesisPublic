#pragma once

#include <string>
#include <filesystem>
#include <cstdio>

#include "..\Logger\FileLogger.h"

class FolderManager {
private:
	static std::string output_path;
	static std::string interim_path;
	static void clear_folder(std::filesystem::path path);
public:
	static void clear_output_folder() { clear_folder(output_path); };
	static void clear_interim_folder() { clear_folder(interim_path); };
	~FolderManager() = delete;
};