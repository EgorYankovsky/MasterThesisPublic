#include "MainHeader.h"

#include "Logger/ConsoleLogger.h"
#include "Logger/AlertMessage.h"

int main() {
    std::unique_ptr<ILogger> lgr = std::make_unique<ConsoleLogger>();
    lgr->visit_alert_message(std::make_unique<AlertMessage>("Test alert."));
    
    //std::unique_ptr<IReader> reader = std::make_unique<EquationInfoReader>();
    //reader->read(kProblemInfoPath);
    //auto buffer = reader->get_buffer();
    //reader = std::make_unique<TimeReader>();
    return 0;
}