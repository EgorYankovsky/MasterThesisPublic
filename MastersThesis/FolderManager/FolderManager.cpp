#include "FolderManager.h"

std::string FolderManager::interim_path = "Data\\Interim\\";

std::string FolderManager::output_path = "Data\\Output\\";

void FolderManager::clear_folder(std::filesystem::path path) {
    FileLogger* fl = new FileLogger();
    try {
        fl->write_pass_message("Deleting files at " + path.u8string() + " started.");
        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            if (entry.is_directory()) clear_folder(entry.path());
            else remove(entry.path());
        }
        fl->write_pass_message("Deleting files at " + path.u8string() + " finished.");
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected error arise at FolderManager::clear_folder");
    }
    delete fl;
}