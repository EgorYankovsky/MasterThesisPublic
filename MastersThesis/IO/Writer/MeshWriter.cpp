#include "MeshWriter.h"

std::string MeshWriter::output_path_2D_mesh = "Data\\Interim\\Mesh2D\\";
std::string MeshWriter::output_path_3D_mesh = "";
std::string MeshWriter::output_path_time_mesh = "Data\\Interim\\MeshTime\\";

void MeshWriter::write_2D_mesh(const CylindricalMesh* mesh) {
    std::unique_ptr<FileLogger> logger = std::make_unique<FileLogger>();
    logger->write_default_message("Started output writing points, local elements and borders of 2D mesh.");
    try {
       
        // Create output buffer and write points.
        std::ofstream fout(output_path_2D_mesh + "Points.txt");
        if (!fout.is_open()) throw std::runtime_error("File isn't opened.");
        fout << "[Points amount] " << mesh->get_points().size() << std::endl;
        fout << "<r_i> <z_i>" << std::endl;
        for (const auto& point : mesh->get_points())
            fout << std::setprecision(15) << std::scientific << point.r << " " << point.z << std::endl;
        fout.close();
        logger->write_default_message("Points written");

        // Write local elements.
        fout.open(output_path_2D_mesh + "Elements.txt");
        if (!fout.is_open()) throw std::runtime_error("File isn't opened.");
        fout << "[Elements amount] " << mesh->get_local_elements().size() << std::endl;
        fout << "<points references> <mu> <sigma> <gamma>" << std::endl;
        for (const auto& elem : mesh->get_local_elements()) {
            fout << elem.area[0] << " " << elem.area[1] << " " << elem.area[2] << " " << elem.area[3] << " ";
            fout << std::setprecision(15) << std::scientific << elem.mu << " " << elem.sigma << " " << elem.gamma << std::endl;
        }
        fout.close();
        logger->write_default_message("Elements written");

        // Write borders.
        fout.open(output_path_2D_mesh + "Borders.txt");
        if (!fout.is_open()) throw std::runtime_error("File isn't opened.");
        fout << "[Borders amount] " << mesh->get_borders().size() << std::endl;
        fout << "<border type> <fotmula num> <points references>" << std::endl;
        for (const auto& border : mesh->get_borders())
            fout << border.border_type << " " << border.formula_num << " " << border.edge_points.first << " " 
                                                                           << border.edge_points.second << std::endl;
        fout.close();
        logger->write_default_message("Borders written");
    }
    catch (const std::runtime_error& rterr) {
        logger->write_alert_message(std::string("Runtime error during writing 2-dim mesh. ") + rterr.what());
    }
    catch (const std::exception& ex) {
        logger->write_alert_message("Unexpected failure during writing 2-dim mesh." + std::string(ex.what()));
    }
    logger->write_pass_message("2D mesh written.");
}

void MeshWriter::write_time_mesh(const TimeMesh* mesh) {
    std::unique_ptr<FileLogger> logger = std::make_unique<FileLogger>();
    logger->write_default_message("Started output writing time nodes of time mesh.");
    try {

        // Create output buffer and write time nodes.
        std::ofstream fout(output_path_time_mesh + "Time nodes.txt");
        if (!fout.is_open()) throw std::runtime_error("File isn't opened.");
        fout << "[Time nodes amount] " << mesh->get_time_nodes().size() << std::endl;
        fout << "<t_i>" << std::endl;
        for (const auto& node : mesh->get_time_nodes())
            fout << std::setprecision(15) << std::scientific << node << std::endl;
        fout.close();
        logger->write_default_message("Time nodes written");
    }
    catch (const std::runtime_error& rterr) {
        logger->write_alert_message(std::string("Runtime error during writing time mesh. ") + rterr.what());
    }
    catch (const std::exception& ex) {
        logger->write_alert_message("Unexpected failure during writing time mesh." + std::string(ex.what()));
    }
    logger->write_pass_message("Time mesh written.");
}