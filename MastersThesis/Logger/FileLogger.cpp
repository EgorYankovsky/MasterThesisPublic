#include "FileLogger.h"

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

void FileLogger::write_alert_message(std::string msg) {
    std::unique_ptr<AlertMessage> alert_message = std::make_unique<AlertMessage>(msg);
    if (!_header_was_written) write_header();
    std::ofstream fout(kPathToLogFile, std::ios::out | std::ios::app);
    fout << alert_message->build_message();
    fout.close();
    std::unique_ptr<ConsoleLogger> exit_logger = std::make_unique<ConsoleLogger>();
    exit_logger->write_alert_message("Fatal error. Check Log.txt.");
    exit(-1);
}

void FileLogger::write_warning_message(std::string msg) {
    std::unique_ptr<WarningMessage> warning_messge = std::make_unique<WarningMessage>(msg);
    if (!_header_was_written) write_header();
    std::ofstream fout(kPathToLogFile, std::ios::out | std::ios::app);
    fout << warning_messge->build_message();
    fout.close();
    std::unique_ptr<ConsoleLogger> console_logger = std::make_unique<ConsoleLogger>();
    console_logger->write_warning_message("Some runtime warning arose. Check Log.txt.");
}

void FileLogger::write_default_message(std::string msg) {
    auto default_message = std::make_unique<DefaultMessage>(msg);
    if (!_header_was_written) write_header();
    std::ofstream fout(kPathToLogFile, std::ios::out | std::ios::app);
    fout << default_message->build_message();
    fout.close();
}

void FileLogger::write_pass_message(std::string msg) {
    auto pass_message = std::make_unique<PassMessage>(msg);
    if (!_header_was_written) write_header();
    std::ofstream fout(kPathToLogFile, std::ios::out | std::ios::app);
    fout << pass_message->build_message();
    fout.close();
}
