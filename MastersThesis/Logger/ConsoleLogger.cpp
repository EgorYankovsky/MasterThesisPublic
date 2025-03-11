#include "ConsoleLogger.h"

void ConsoleLogger::visit_alert_message(std::unique_ptr<AlertMessage> msg) {
    Beep(440, 1000);
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 91);
    std::time_t current_time = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    std::cout << "[" << current_time << "] " << "Alert: " << msg;
}

void ConsoleLogger::visit_warning_message(std::unique_ptr<WarningMessage> msg) {
}

void ConsoleLogger::visit_default_message(std::unique_ptr<DefaultMessage> msg) {
}

void ConsoleLogger::visit_pass_message(std::unique_ptr<PassMessage> msg) {

}
