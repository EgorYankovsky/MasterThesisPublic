#include "InverseTask.h"

void InverseTask::prepare_default_direct_task_solver() {

}

void InverseTask::generate_synthetic_data() {
    std::unique_ptr<FileLogger> fl = std::make_unique<FileLogger>();
    try {
        if (_direct_task_solver == nullptr_t())
            throw std::runtime_error("Direct task solver isn't initialized.");
    }
    catch (std::runtime_error& rt) {
        fl->write_alert_message("Runtime error at InverseTask::generate_synthetic_data: " + std::string(rt.what()));
    }
    catch (std::exception& ex) {
        fl->write_alert_message("Unexpected exception at InverseTask::generate_synthetic_data: " + std::string(ex.what()));
    }
}
