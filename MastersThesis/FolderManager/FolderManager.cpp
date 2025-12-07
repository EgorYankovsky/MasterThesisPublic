#include "FolderManager.h"

std::string FolderManager::_interim_path = "Data\\Interim\\";

std::string FolderManager::_output_path = "Data\\Output\\";

std::string FolderManager::_entire_field_mesh_path = "Data\\Interim\\Mesh2D\\";

std::string FolderManager::_entire_field_solution_path = "Data\\Output\\Entire-field\\";

void 
FolderManager::clear_folder(std::filesystem::path path) {
    FileLogger* fl = new FileLogger();
    try {
        //fl->write_pass_message("Deleting files at " + path.u8string() + " started.");
        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            if (entry.is_directory()) clear_folder(entry.path());
            else remove(entry.path());
        }
        //fl->write_pass_message("Deleting files at " + path.u8string() + " finished.");
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected error arise at FolderManager::clear_folder");
    }
    delete fl;
}

bool 
FolderManager::is_2D_solution_exists() {
    FileLogger* fl = new FileLogger();
    size_t files_amount(0);
    try {
        fl->write_pass_message("Checking files at " + _entire_field_solution_path + " started.");
        for (const auto& entry : std::filesystem::directory_iterator(_entire_field_solution_path))
            if (entry.is_regular_file()) ++files_amount;
        fl->write_pass_message("Checking files at " + _entire_field_solution_path + " finished.");
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected error arise at FolderManager::clear_folder");
    }
    delete fl;
    return files_amount > 0;
}

bool 
FolderManager::is_2D_mesh_exists() {
    FileLogger* fl = new FileLogger();
    bool is_points_file_exist = false;
    bool is_elements_file_exist = false;
    bool is_borders_file_exist = false;
    try {
        fl->write_pass_message("Checking files at " + _entire_field_mesh_path + " started.");
        is_points_file_exist = std::filesystem::exists(_entire_field_mesh_path + "Points.txt");
        is_elements_file_exist = std::filesystem::exists(_entire_field_mesh_path + "Elements.txt");
        is_borders_file_exist = std::filesystem::exists(_entire_field_mesh_path + "Borders.txt");
        fl->write_pass_message("Checking files at " + _entire_field_mesh_path + " finished.");
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected error arise at FolderManager::clear_folder");
    }
    delete fl;
    return is_points_file_exist and is_elements_file_exist and is_borders_file_exist;
}

size_t 
FolderManager::get_3D_solutions_amount() {
    return 0;
}

size_t 
FolderManager::get_3D_meshes_amount() {
    return 0;
}