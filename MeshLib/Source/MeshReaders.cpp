#include "pch.h"
#include "Include/MeshReaders.h"

using pointXYZ = std::array<double_t, 3>;
using field2D  = std::pair<std::array<size_t, 4>, std::array<double_t, 3>>;
using field3D  = std::pair<std::array<size_t, 6>, std::array<double_t, 3>>;

#pragma region CustomReaders
auto
IO::read_cylindrical_mesh(const std::string& file_path) -> SimpleCylindrical2DBuffer {

    auto set_axis_parameters = [](std::vector<double_t>& nodes_axis
                                , std::vector<std::pair<size_t, double_t>>& nodes_axis_infos
                                , std::vector<std::string>::iterator& message_iterator) {

            std::regex inline_template_1(R"(-\d+(\.\d+)|\d+(\.\d+)?)");
            auto begin = std::sregex_iterator(message_iterator->begin(), message_iterator->end(), inline_template_1);
            auto end = std::sregex_iterator();
            for (std::sregex_iterator i = begin; i != end; ++i) nodes_axis.push_back(std::stod(i->str()));
            message_iterator++;
            std::regex inline_template_2(R"((\d+)\s(\d+(\.\d+)?))");
            begin = std::sregex_iterator(message_iterator->begin(), message_iterator->end(), inline_template_2);
            end = std::sregex_iterator();
            for (std::sregex_iterator i = begin; i != end; ++i)
                nodes_axis_infos.emplace_back(std::stoull((*i)[1].str()), std::stod((*i)[2].str()));
            message_iterator++;
        };

    auto set_area = [](std::vector<std::string>::iterator& iter) -> field2D {
            const double_t kmu0 = 1.25663706143 * 1e-6;
            std::regex line_regex(R"((\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s(mu0|\d+\.\d+?)\s(\d+\.\d+?)\s(\d+\.\d+?))");
            std::smatch match;
            std::regex_search(*iter++, match, line_regex);
            std::array<size_t, 4> arr = { std::stoull(match[1].str()), std::stoull(match[2].str()),
                                          std::stoull(match[3].str()), std::stoull(match[4].str()) };
            return field2D{ arr, {match[5].str() == "mu0" ? kmu0 : std::stod(match[5].str()),
                                  std::stod(match[6].str()), std::stod(match[7].str() + match.suffix().str())} };
        };

    auto set_border = [](std::vector<std::string>::iterator& iter) -> std::array<size_t, 6> {
            std::regex line_regex(R"((\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+))");
            std::smatch match;
            std::regex_search(*iter++, match, line_regex);
            return std::array<size_t, 6>{std::stoull(match[1].str()), std::stoull(match[2].str()), std::stoull(match[3].str()), 
                                         std::stoull(match[4].str()), std::stoull(match[5].str()), std::stoull(match[6].str()) };
        };

    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    read_logger->write_default_message("Started reading area info file.");
    try {

        // Check file extinction.
        if (!std::filesystem::exists(file_path)) throw std::runtime_error("Can't find file " + file_path);
        std::ifstream fin(file_path);
        if (!fin.is_open()) throw std::runtime_error("File isn't opened.");

        // Read file and select necessary data.
        std::stringstream segment(std::string((std::istreambuf_iterator<char>(fin)), (std::istreambuf_iterator<char>())));
        std::vector<std::string> content_lines;
        std::string templ;
        while (std::getline(segment, templ, '\n')) content_lines.push_back(templ);
        for (auto& content_line : content_lines) {
            std::regex inline_pattern(R"(\[.*\]\s*(.*))");
            std::smatch match;
            if (std::regex_search(content_line, match, inline_pattern)) content_line = match[1];
        }
        for (size_t i(0); i < content_lines.size(); ++i)
            if (content_lines[i].size() == 0) {
                for (size_t j(i); j < content_lines.size() - 1; ++j)
                    std::swap(content_lines[j], content_lines[j + 1]);
                content_lines.pop_back();
            }

        // Set area mesh parameters.
        //MeshType mt; set_mesh_type(mt, content_lines[0]);
        //SystemOfAxes soa; set_system_of_axes(soa, content_lines[1]);
        
        decltype(auto) content_iter = content_lines.begin();

        // Set axis information.
        std::vector<double_t> nodes_first_axis;
        std::vector<std::pair<size_t, double_t>> nodes_first_axis_infos;
        set_axis_parameters(nodes_first_axis, nodes_first_axis_infos, content_iter);
        std::vector<double_t> nodes_third_axis;
        std::vector<std::pair<size_t, double_t>> nodes_third_axis_infos;
        set_axis_parameters(nodes_third_axis, nodes_third_axis_infos, content_iter);

        // Set areas information.
        size_t areas_amount = std::stoull(content_iter->c_str()); content_iter++;
        std::vector<field2D> areas;
        for (size_t i(0); i < areas_amount; ++i) areas.push_back(set_area(content_iter));
        
        // Set borders information.
        size_t borders_amount = std::stoull(content_iter->c_str()); content_iter++;
        std::vector<std::array<size_t, 6>> borders;
        for (size_t i(0); i < borders_amount; ++i) borders.push_back(set_border(content_iter));

        // Create buffer.
        fin.close();
        return SimpleCylindrical2DBuffer(nodes_first_axis, nodes_first_axis_infos,
                                         nodes_third_axis, nodes_third_axis_infos,
                                         areas_amount, areas, 
                                         borders_amount, borders);
    }
    catch (const std::runtime_error& rterr) {
        read_logger->write_alert_message(std::string("Runtime error during reading area info file. ") + rterr.what());
    }
    catch (const std::exception&) {
        read_logger->write_alert_message("Unexpected failure during reading area info file.");
    }
    read_logger->write_pass_message("Area info file read.");
}

auto
IO::read_simple_cartesian_mesh(const std::string& file_path) -> SimpleCartesian3DBuffer {
    
    auto set_axis_parameters = [](std::vector<double_t>& nodes_axis
                                , std::vector<std::pair<size_t, double_t>>& nodes_axis_infos
                                , std::vector<std::string>::iterator& message_iterator) {

            std::regex inline_template_1(R"(-\d+(\.\d+)|\d+(\.\d+)?)");
            auto begin = std::sregex_iterator(message_iterator->begin(), message_iterator->end(), inline_template_1);
            auto end = std::sregex_iterator();
            for (std::sregex_iterator i = begin; i != end; ++i) nodes_axis.push_back(std::stod(i->str()));
            message_iterator++;
            std::regex inline_template_2(R"((\d+)\s(\d+(\.\d+)?))");
            begin = std::sregex_iterator(message_iterator->begin(), message_iterator->end(), inline_template_2);
            end = std::sregex_iterator();
            for (std::sregex_iterator i = begin; i != end; ++i)
                nodes_axis_infos.emplace_back(std::stoull((*i)[1].str()), std::stod((*i)[2].str()));
            message_iterator++;
        };

    auto set_area = [](std::vector<std::string>::iterator& iter) -> field3D {
            const double_t kmu0 = 1.25663706143 * 1e-6;
            std::regex line_regex(R"((\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s(mu0|\d+\.\d+?)\s(\d+\.\d+?)\s(\d+\.\d+?))");
            std::smatch match;
            std::regex_search(*iter++, match, line_regex);
            std::array<size_t, 6> arr = { std::stoull(match[1].str()), std::stoull(match[2].str()),
                                          std::stoull(match[3].str()), std::stoull(match[4].str()),
                                          std::stoull(match[5].str()), std::stoull(match[6].str()) };
            return field3D{ arr, {match[7].str() == "mu0" ? kmu0 : std::stod(match[7].str()),
                            std::stod(match[8].str()), std::stod(match[9].str() + match.suffix().str())} };
        };

    auto set_border = [](std::vector<std::string>::iterator& iter) -> std::array<size_t, 8> {
        std::regex line_regex(R"((\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+))");
        std::smatch match;
        std::regex_search(*iter++, match, line_regex);
        std::array<size_t, 6> arr = { std::stoull(match[3].str()), std::stoull(match[4].str()),
                                      std::stoull(match[5].str()), std::stoull(match[6].str()),
                                      std::stoull(match[7].str()), std::stoull(match[8].str()) };
        return std::array<size_t, 8>{ std::stoull(match[1].str()), std::stoull(match[2].str()),
                                      std::stoull(match[3].str()), std::stoull(match[4].str()),
                                      std::stoull(match[5].str()), std::stoull(match[6].str()),
                                      std::stoull(match[7].str()), std::stoull(match[8].str()) };
        };

    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    try {
        uint16_t current_anomaly_i = 0;
        read_logger->write_default_message("Started reading anomaly : " + std::to_string(current_anomaly_i));

        // Check file extinction.
        if (!std::filesystem::exists(file_path)) throw std::invalid_argument("Can't find file.");
        std::ifstream fin(file_path);
        if (!fin.is_open()) throw std::runtime_error("File isn't opened.");

        // Read file and select necessary data.
        std::stringstream segment(std::string((std::istreambuf_iterator<char>(fin)), (std::istreambuf_iterator<char>())));
        std::vector<std::string> content_lines;
        std::string templ;
        while (std::getline(segment, templ, '\n')) content_lines.push_back(templ);
        for (auto& content_line : content_lines) {
            std::regex inline_pattern(R"(\[.*\]\s*(.*))");
            std::smatch match;
            if (std::regex_search(content_line, match, inline_pattern)) content_line = match[1];
        }
        for (size_t i(0); i < content_lines.size(); ++i)
            if (content_lines[i].size() == 0) {
                for (size_t j(i); j < content_lines.size() - 1; ++j)
                    std::swap(content_lines[j], content_lines[j + 1]);
                content_lines.pop_back();
            }

        // Set area mesh parameters.
        //MeshType mt; set_mesh_type(mt, content_lines[0]);
        //SystemOfAxes soa; set_system_of_axes(soa, content_lines[1]);

        decltype(auto) content_iter = content_lines.begin();


        // Set axis information.
        std::vector<double_t> nodes_first_axis;
        std::vector<std::pair<size_t, double_t>> nodes_first_axis_infos;
        set_axis_parameters(nodes_first_axis, nodes_first_axis_infos, content_iter);
        std::vector<double_t> nodes_second_axis;
        std::vector<std::pair<size_t, double_t>> nodes_second_axis_infos;
        set_axis_parameters(nodes_second_axis, nodes_second_axis_infos, content_iter);
        std::vector<double_t> nodes_third_axis;
        std::vector<std::pair<size_t, double_t>> nodes_third_axis_infos;
        set_axis_parameters(nodes_third_axis, nodes_third_axis_infos, content_iter);

        // Set areas information.
        size_t areas_amount = std::stoull(content_iter->c_str()); content_iter++;
        std::vector<field3D> areas;
        for (size_t i(0); i < areas_amount; ++i) areas.push_back(set_area(content_iter));

        // Set borders information.
        size_t borders_amount = std::stoull(content_iter->c_str()); content_iter++;
        std::vector<std::array<size_t, 8>> borders;
        for (size_t i(0); i < borders_amount; ++i) borders.push_back(set_border(content_iter));

        // Create buffer.
        fin.close();
        current_anomaly_i++;
        return SimpleCartesian3DBuffer(nodes_first_axis, nodes_first_axis_infos,
                                       nodes_second_axis, nodes_second_axis_infos,
                                       nodes_third_axis, nodes_third_axis_infos,
                                       areas_amount, areas, borders_amount, borders);
        
    }
    catch (const std::runtime_error& rterr) {
        read_logger->write_alert_message(std::string("Runtime error during reading area info file. ") + rterr.what());
    }
    catch (const std::exception&) {
        read_logger->write_alert_message("Unexpected failure during reading area info file.");
    }
    read_logger->write_pass_message("Area info file read.");
}

auto
IO::read_curved_cartesian_mesh(const std::string& file_path) -> CurvedCartesian3DBuffer {
    
    auto set_points = [](const size_t& surfaces_x,
                         std::vector<std::array<double_t, 3>>& points,
                         std::vector<std::string>::iterator& message_iterator) {
            std::regex inline_template_1(R"(-\d+(\.\d+)|\d+(\.\d+)?)");
            auto begin = std::sregex_iterator(message_iterator->begin(), message_iterator->end(), inline_template_1);
            auto end = std::sregex_iterator();
            for (std::sregex_iterator i = begin; i != end;) points.emplace_back(pointXYZ{ std::stod((i++)->str()),
                                                                                          std::stod((i++)->str()),
                                                                                          std::stod((i++)->str()) });
            message_iterator++;
    };


    auto set_delimeters = [](std::vector<std::pair<size_t, double_t>>& delimeters
                           , std::vector<std::string>::iterator& message_iterator) {
            std::regex inline_template_2(R"((\d+)\s(\d+(\.\d+)?))");
            auto begin = std::sregex_iterator(message_iterator->begin(), message_iterator->end(), inline_template_2);
            auto end = std::sregex_iterator();
            for (std::sregex_iterator i = begin; i != end; ++i)
                delimeters.emplace_back(std::stoull((*i)[1].str()), std::stod((*i)[2].str()));
            message_iterator++;
        };

    auto set_area = [](std::vector<std::string>::iterator& message) -> field3D {
        const double_t kmu0 = 1.25663706143 * 1e-6;
        std::regex line_regex(R"((\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s(mu0|\d+\.\d+?)\s(\d+\.\d+?)\s(\d+\.\d+?))");
        std::smatch match;
        std::regex_search(*message++, match, line_regex);
        std::array<size_t, 6> arr = { std::stoull(match[1].str()), std::stoull(match[2].str()),
                                      std::stoull(match[3].str()), std::stoull(match[4].str()),
                                      std::stoull(match[5].str()), std::stoull(match[6].str()) };
        return field3D{ arr, {match[7].str() == "mu0" ? kmu0 : std::stod(match[7].str()),
                              std::stod(match[8].str()), std::stod(match[9].str() + match.suffix().str())} };
        };

    auto set_border = [](std::vector<std::string>::iterator& message) -> std::array<size_t, 8> {
        std::regex line_regex(R"((\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+))");
        std::smatch match;
        std::regex_search(*message++, match, line_regex);
        std::array<size_t, 6> arr = { std::stoull(match[3].str()), std::stoull(match[4].str()),
                                      std::stoull(match[5].str()), std::stoull(match[6].str()),
                                      std::stoull(match[7].str()), std::stoull(match[8].str()) };        
        return std::array<size_t, 8>{std::stoull(match[1].str()), std::stoull(match[2].str()),
            std::stoull(match[3].str()), std::stoull(match[4].str()),
            std::stoull(match[5].str()), std::stoull(match[6].str()),
            std::stoull(match[7].str()), std::stoull(match[8].str())};
        };
    
    
    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    try {
        read_logger->write_default_message("Started reading anomaly.");
        
        // Check file extinction.
        if (!std::filesystem::exists(file_path)) throw std::invalid_argument("Can't find file.");
        std::ifstream fin(file_path);
        if (!fin.is_open()) throw std::runtime_error("File isn't opened.");

        // Read file and select necessary data.
        std::stringstream segment(std::string((std::istreambuf_iterator<char>(fin)), (std::istreambuf_iterator<char>())));
        std::vector<std::string> content_lines;
        std::string templ;
        while (std::getline(segment, templ, '\n')) content_lines.push_back(templ);
        for (auto& content_line : content_lines) {
            std::regex inline_pattern(R"(\[.*\]\s*(.*))");
            std::smatch match;
            if (std::regex_search(content_line, match, inline_pattern)) content_line = match[1];
        }
        for (size_t i(0); i < content_lines.size(); ++i)
            if (content_lines[i].size() == 0) {
                for (size_t j(i); j < content_lines.size() - 1; ++j)
                    std::swap(content_lines[j], content_lines[j + 1]);
                content_lines.pop_back();
                i--;
            }

        decltype(auto) content_iter = content_lines.begin();

        // Set axis information.
        size_t additional_surfaces_amount_x = std::stoull(*content_iter++),
               additional_surfaces_amount_y = std::stoull(*content_iter++),
               additional_surfaces_amount_z = std::stoull(*content_iter++);
        
        // Set points information.
        std::vector<std::array<double_t, 3>> points{};
        for (size_t i(0); i < additional_surfaces_amount_y * additional_surfaces_amount_z; ++i)
            set_points(additional_surfaces_amount_x, points, content_iter);


        // Set points delimeters information.
        std::vector<std::pair<size_t, double_t>> delimeters_x{}, delimeters_y{}, delimeters_z{};
        set_delimeters(delimeters_x, content_iter);
        set_delimeters(delimeters_y, content_iter);
        set_delimeters(delimeters_z, content_iter);
        
        // Set areas information.
        size_t areas_amount = std::stoull(*content_iter++);
        std::vector<field3D> areas;
        for (size_t i(0); i < areas_amount; ++i) areas.push_back(set_area(content_iter));

        // Set borders information.
        size_t borders_amount = std::stoull(*content_iter++);
        std::vector<std::array<size_t, 8>> borders;
        for (size_t i(0); i < borders_amount; ++i) borders.push_back(set_border(content_iter));

        // Create buffer.
        fin.close();
        return CurvedCartesian3DBuffer(additional_surfaces_amount_x, additional_surfaces_amount_y, additional_surfaces_amount_z,
                                       points, 
                                       areas_amount, areas, 
                                       delimeters_x, delimeters_y, delimeters_z, 
                                       borders_amount, borders);
    }
    catch (const std::runtime_error& rterr) {
        read_logger->write_alert_message(std::string("Runtime error during reading area info file. ") + rterr.what());
    }
    catch (const std::exception&) {
        read_logger->write_alert_message("Unexpected failure during reading area info file.");
    }
    return CurvedCartesian3DBuffer();
}

auto 
IO::read_time_mesh(const std::string& file_path) -> TimeBuffer {
    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    read_logger->write_default_message("Started reading time info file.");
    try {
        if (!std::filesystem::exists(file_path)) throw std::runtime_error("Can't find file " + file_path);
        std::ifstream fin(file_path);
        if (!fin.is_open()) throw std::runtime_error("File isn't opened.");

        // Separate data to chars.

        std::stringstream segment(std::string((std::istreambuf_iterator<char>(fin)), (std::istreambuf_iterator<char>())));
        std::vector<std::string> content_lines;
        std::string templ;
        while (std::getline(segment, templ, '\n')) content_lines.push_back(templ);
        for (auto& content_line : content_lines) {
            std::regex inline_pattern(R"(\[.*\]\s*(.*))");
            std::smatch match;
            if (std::regex_search(content_line, match, inline_pattern)) content_line = match[1];
        }

        decltype(auto) content_iter = content_lines.begin();

        // Read points.

        std::vector<double_t> t;
        std::regex inline_template_1(R"(\d+(\.\d+)?)");
        auto begin = std::sregex_iterator(content_iter->begin(), content_iter->end(), inline_template_1);
        auto end = std::sregex_iterator(); content_iter++;
        for (std::sregex_iterator i = begin; i != end; ++i) t.push_back(std::stod(i->str()));

        // Read points delimeters.

        std::vector<std::pair<size_t, double_t>> infos;
        std::regex inline_template_2(R"((\d+)\s(\d+(\.\d+)?))");
        begin = std::sregex_iterator(content_iter->begin(), content_iter->end(), inline_template_2);
        end = std::sregex_iterator(); content_iter++;
        for (std::sregex_iterator i = begin; i != end; ++i)
            infos.emplace_back(std::stoull((*i)[1].str()), std::stod((*i)[2].str()));

        // Read time scheme.

        TimeScheme ts;
        if (*content_iter == "Explicit") ts = TimeScheme::Explicit;
        else if (*content_iter == "Implicit") ts = TimeScheme::Implicit;
        else if (*content_iter == "Krank_Nicholson") ts = TimeScheme::Krank_Nicholson;
        else throw std::exception("Unexpected time scheme type");
        content_iter++;
        // Read time basis.

        int16_t basis(std::stoi(*content_iter));
        // Create buffer.

        fin.close();
        return TimeBuffer(t, infos, ts, basis);
    }
    catch (const std::runtime_error& rterr) {
        read_logger->write_alert_message(std::string("Runtime error during reading time info file. ") + rterr.what());
    }
    catch (const std::exception&) {
        read_logger->write_alert_message("Unexpected failure during reading time info file.");
    }
	return TimeBuffer();
}
#pragma endregion

#pragma region DefaultReaders
auto IO::read_cylindrical_mesh() -> SimpleCylindrical2DBuffer { return read_cylindrical_mesh(_default_cylindrical_mesh_path); }
auto IO::read_simple_cartesian_mesh() -> SimpleCartesian3DBuffer { return read_simple_cartesian_mesh(_default_simple_cartesian_mesh_path); }
auto IO::read_curved_cartesian_mesh() -> CurvedCartesian3DBuffer { return read_curved_cartesian_mesh(_default_curved_cartesian_mesh_path); }
auto IO::read_time_mesh() -> TimeBuffer { return read_time_mesh(_default_time_mesh_path); }
#pragma endregion