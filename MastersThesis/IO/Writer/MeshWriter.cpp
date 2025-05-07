#include "MeshWriter.h"

std::string MeshWriter::output_path_2D_mesh = "..\\..\\Data\\Interim\\Mesh2D\\";
std::string MeshWriter::output_path_3D_mesh = "";
std::string MeshWriter::output_path_time_mesh = "..\\..\\Data\\Interim\\MeshTime\\";

void MeshWriter::write_2D_mesh(const CylindricalMesh* mesh) {
    std::unique_ptr<FileLogger> logger = std::make_unique<FileLogger>();
    logger->write_default_message("Started reading area info file.");
    try {
       
        // Create output buffer and write points.
        std::ofstream fout(output_path_2D_mesh + "Points.txt");
        if (!fout.is_open()) throw std::runtime_error("File isn't opened.");
        fout << "[Points amount] " << mesh->get_points().size() << std::endl;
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
            fout << std::setprecision(15) << std::scientific << elem.mu << " " << elem.sigma << " " << elem.gamma;
        }
        fout.close();
        logger->write_default_message("Elements written");

        // Write borders.
        fout.open(output_path_2D_mesh + "Borders.txt");
        if (!fout.is_open()) throw std::runtime_error("File isn't opened.");
        fout << "[Borders amount] " << mesh->get_borders().size() << std::endl;
        fout << "<border type> <fotmula num> <points references>" << std::endl;
        for (const auto& border : mesh->get_borders())
            fout << border.border_type << " " << border.formula_num << " " << border.edges[0] << " " 
                                                                           << border.edges[1] << " " 
                                                                           << border.edges[2] << " " 
                                                                           << border.edges[3] << std::endl;
        fout.close();
        logger->write_default_message("Borders written");
    }
    catch (const std::runtime_error& rterr) {
        logger->write_alert_message(std::string("Runtime error during writing 2-dim mesh. ") + rterr.what());
    }
    catch (const std::exception& ex) {
        logger->write_alert_message("Unexpected failure during writing 2-dim mesh." + std::string(ex.what()));
    }
    logger->write_pass_message("Area info file read.");
}
