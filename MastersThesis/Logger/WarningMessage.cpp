#include "WarningMessage.h"

std::string WarningMessage::build_message() const {
    using namespace std::chrono;
    std::time_t current_time = system_clock::to_time_t(system_clock::now());
    std::tm* current_time_local = std::localtime(&current_time);
    char time_str[9];
    strftime(time_str, sizeof(time_str), "%H:%M:%S", current_time_local);
    std::string ans = "[Warning on ";
    ans.append(time_str);
    ans.append("] -> ");
    ans.append(_message);
    return ans + "\n";
}