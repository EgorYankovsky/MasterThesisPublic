#include "pch.h"

#include "../Include/ILogger.h"

auto ILogger::build_alert_message(const std::string& message) -> std::string {
    std::string str = "[Alert on ";
    fill_message_template(str, message);
    return str;
}

auto ILogger::build_default_message(const std::string& message) -> std::string {
    std::string str = "[";
    fill_message_template(str, message);
    return str;
}

auto ILogger::build_pass_message(const std::string& message) -> std::string {
    std::string str = "[Passed on ";
    fill_message_template(str, message);
    return str;
}

auto ILogger::build_warning_message(const std::string& message) -> std::string {
    std::string str = "[Warning on ";
    fill_message_template(str, message);
    return str;
}

void ILogger::fill_message_template(std::string& templ, const std::string& message) {
    using namespace std::chrono;
    std::time_t current_time = system_clock::to_time_t(system_clock::now());
    std::tm* current_time_local = std::localtime(&current_time);
    char time_str[9];
    strftime(time_str, sizeof(time_str), "%H:%M:%S", current_time_local);
    templ.append(time_str);
    templ.append("] -> ");
    templ.append(message);
}