#include "MeasureWriter.h"

std::string MeasureWriter::_path_to_write_E = "Data\\Output\\Measures\\E3D.txt";
std::string MeasureWriter::_path_to_write_EMF = "Data\\Output\\Measures\\EMF3D.txt";
std::string MeasureWriter::_path_to_write_B = "Data\\Output\\Measures\\B.txt";
std::string MeasureWriter::_path_to_write_H = "Data\\Output\\Measures\\H.txt";

void 
MeasureWriter::write(std::vector<std::vector<double_t>>* measures, std::string path) {
    std::unique_ptr<FileLogger> logger = std::make_unique<FileLogger>();
    logger->write_default_message("Started output writing points, local elements and borders of 2D mesh.");
    try {
        // Create output buffer and write points.
        std::ofstream fout(path);
        if (!fout.is_open()) throw std::runtime_error("File isn't opened.");
        fout << "[Time sec]\t\t"; for (size_t i(0); i < measures->at(0).size() - 1; ++i) fout << "[Receiver " << i + 1 << "]\t\t";
        fout << std::endl;
        for (auto measure = measures->begin(); measure != measures->end(); ++measure) {
            for (auto value = measure->begin(); value != measure->end(); ++value)
                fout << std::scientific << std::setprecision(15) << *value << " ";
            fout << std::endl;
        }
        logger->write_default_message("Points written");
    }
    catch (const std::runtime_error& rterr) {
        logger->write_alert_message(std::string("Runtime error during writing 2-dim mesh. ") + rterr.what());
    }
    catch (const std::exception& ex) {
        logger->write_alert_message("Unexpected failure during writing 2-dim mesh." + std::string(ex.what()));
    }
    logger->write_pass_message("2D mesh written.");
}