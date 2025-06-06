#include "SolutionWriter.h"

std::string SolutionWriter::_2D_solution_path = "Data/Output/Entire-field/";
std::string SolutionWriter::_3D_solution_path = "Data/Output/Anomalies/";

void SolutionWriter::write(std::vector<GlobalVector>* solutions, std::string path) {
    std::unique_ptr<FileLogger> logger = std::make_unique<FileLogger>();
    logger->write_default_message("Started output writing solutions of 2D problem.");
    try {
        size_t current_solution(0);
        std::ofstream fout;
        for (auto solution_iter = solutions->begin(); solution_iter != solutions->end(); ++solution_iter) {
            fout.open(path + "Solution" + std::to_string(current_solution) + ".txt");
            if (!fout.is_open()) throw std::runtime_error("File isn't opened.");
            for (size_t i(0); i < (*solution_iter).get_size(); ++i) {
                // hope your eyes will blow up.
                // change from (*solution_iter).operator()(i) to solution_iter->at(i)
                fout << std::scientific << std::setprecision(15) << (*solution_iter).operator()(i) << std::endl;
            }
            logger->write_default_message("Solution" + std::to_string(current_solution) + " written.");
            ++current_solution;
            fout.close();
        }
    }
    catch (const std::runtime_error& rterr) {
        logger->write_alert_message(std::string("Runtime error during writing 2-dim mesh. ") + rterr.what());
    }
    catch (const std::exception& ex) {
        logger->write_alert_message("Unexpected failure during writing 2-dim mesh." + std::string(ex.what()));
    }
    logger->write_pass_message("2D solution written.");
}