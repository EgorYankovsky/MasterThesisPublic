#include "InverseTaskInfoReader.h"

const std::string InverseTaskInfoReader::default_path = "Data\\Input\\InverseTask\\ProblemInfo.txt";

void InverseTaskInfoReader::set_parameters(std::vector<double_t>& params, const std::string& info) {
    std::regex line_regex(R"([+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?)");
    std::smatch match;
    auto words_begin = std::sregex_iterator(info.begin(), info.end(), line_regex);
    auto words_end = std::sregex_iterator();
    for (auto& it = words_begin; it != words_end; ++it) params.push_back(std::stod(it->str()));
}

void InverseTaskInfoReader::read(const std::string& file_path) {
    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    read_logger->write_default_message("Started reading equation info file.");
    try {
        if (!std::filesystem::exists(file_path)) throw std::invalid_argument("Can't find file " + file_path);
        std::ifstream fin(file_path);
        if (!fin.is_open()) throw std::runtime_error("File isn't opened.");
        std::stringstream segment(std::string((std::istreambuf_iterator<char>(fin)), (std::istreambuf_iterator<char>())));
        std::vector<std::string> content_lines;
        std::string templ;
        while (std::getline(segment, templ, '\n')) content_lines.push_back(templ);
        for (auto& content_line : content_lines) {
            std::regex inline_pattern(R"(\[.*\]\s*(.*))");
            std::smatch match;
            if (std::regex_search(content_line, match, inline_pattern)) content_line = match[1];
        }
        InverseTaskType tt = InverseTaskType::NotDeclared;
        if (content_lines[0] == "geometry") tt = InverseTaskType::Geometry;
        else if (content_lines[0] == "physical") tt = InverseTaskType::Physical;
        else throw std::runtime_error("Unexpected equation type: " + content_lines[0]);
        std::vector<double_t> pp{}; set_parameters(pp, content_lines[1]);
        std::vector<double_t> gp{}; set_parameters(gp, content_lines[2]);
        buffer = InverseTaskInfoBuffer(tt, pp, gp);
        fin.close();
    }
    catch (const std::invalid_argument& iaerr) {
        read_logger->write_alert_message(std::string("Invalid argument at EquationInfoReader::read. ") + iaerr.what());
    }
    catch (const std::runtime_error& rterr) {
        read_logger->write_alert_message(std::string("Runtime error during reading equation info file. ") + rterr.what());
    }
    catch (const std::exception&) {
        read_logger->write_alert_message("Unexpected failure during reading equation info file.");
    }
    read_logger->write_pass_message("Equation info file read.");
}