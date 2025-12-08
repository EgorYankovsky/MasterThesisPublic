#include "pch.h"
#include "../../Include/Loggers/FileLogger.h"

bool FileLogger::_header_was_written = false;

void FileLogger::write_header() {
    _header_was_written = true;
    std::ofstream fout(kPathToLogFile);
    if (!fout.is_open()) {
        std::unique_ptr<ILogger> lgr = std::make_unique<ConsoleLogger>();
        lgr->write_alert_message("Can't open log file.");
        exit(-1);
    }
    fout.clear();
    std::string msg = "Debug info file logger.";
    for (size_t i(0); i < msg.size() + 4; ++i) fout << "*";
    fout << std::endl;
    fout << "* " << msg << " *" << std::endl;
    for (size_t i(0); i < msg.size() + 4; ++i) fout << "*";
    fout << std::endl;
    fout << std::endl;
    fout.close();
}

void FileLogger::write_alert_message(const std::string& msg) {
    decltype(msg) alert_msg = build_alert_message(msg);
    if (!_header_was_written) write_header();
    std::ofstream fout(kPathToLogFile, std::ios::out | std::ios::app);
    fout << alert_msg << std::endl;
    fout.close();
    std::unique_ptr<ConsoleLogger> exit_logger = std::make_unique<ConsoleLogger>();
    exit_logger->write_alert_message("Fatal error. Check Log.txt.");
    exit(-1);
}

void FileLogger::write_warning_message(const std::string& msg) {
    decltype(msg) warning_message = build_warning_message(msg);
    if (!_header_was_written) write_header();
    std::ofstream fout(kPathToLogFile, std::ios::out | std::ios::app);
    fout << warning_message << std::endl;
    fout.close();
    std::unique_ptr<ConsoleLogger> console_logger = std::make_unique<ConsoleLogger>();
    console_logger->write_warning_message("Some runtime warning arose. Check Log.txt.");
}

void FileLogger::write_default_message(const std::string& msg) {
    decltype(msg) default_message = build_default_message(msg);
    if (!_header_was_written) write_header();
    std::ofstream fout(kPathToLogFile, std::ios::out | std::ios::app);
    fout << default_message << std::endl;
    fout.close();
}

void FileLogger::write_pass_message(const std::string& msg) {
    decltype(msg) pass_message = build_pass_message(msg);
    if (!_header_was_written) write_header();
    std::ofstream fout(kPathToLogFile, std::ios::out | std::ios::app);
    fout << pass_message << std::endl;
    fout.close();
}
