#include "ConsoleLogger.h"

bool ConsoleLogger::_header_was_written = false;

void ConsoleLogger::write_header() {
    _header_was_written = true;
    std::string msg = "Debug info console logger running.";
    for (size_t i(0); i < msg.size() + 4; ++i) std::cout << "*";
    std::cout << std::endl;
    std::cout << "* " << msg << " *" << std::endl;
    for (size_t i(0); i < msg.size() + 4; ++i) std::cout << "*";
    std::cout << std::endl;
    std::cout << std::endl;
}

void ConsoleLogger::write_alert_message(std::unique_ptr<AlertMessage> msg) {
    if (!_header_was_written) write_header();
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
    GetConsoleScreenBufferInfo(hConsole, &consoleInfo);
    WORD savedAttributes = consoleInfo.wAttributes;
    
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED);
    std::cout << msg->build_message();
    SetConsoleTextAttribute(hConsole, savedAttributes);
    Beep(200, 1000);
}

void ConsoleLogger::write_warning_message(std::unique_ptr<WarningMessage> msg) {
    if (!_header_was_written) write_header();
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
    GetConsoleScreenBufferInfo(hConsole, &consoleInfo);
    WORD savedAttributes = consoleInfo.wAttributes;
    
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN);
    std::cout << msg->build_message();
    SetConsoleTextAttribute(hConsole, savedAttributes);
    Beep(440, 200);
    Beep(440, 200);
    Beep(440, 200);
}

void ConsoleLogger::write_default_message(std::unique_ptr<DefaultMessage> msg) {
    if (!_header_was_written) write_header();
    std::cout << msg->build_message();
}

void ConsoleLogger::write_pass_message(std::unique_ptr<PassMessage> msg) {
    if (!_header_was_written) write_header();
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
    GetConsoleScreenBufferInfo(hConsole, &consoleInfo);
    WORD savedAttributes = consoleInfo.wAttributes;
    
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN);
    std::cout << msg->build_message();
    SetConsoleTextAttribute(hConsole, savedAttributes);
    Beep(880, 200);
}
