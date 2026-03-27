#include "pch.h"
#include "Include/Readers.h"

#pragma region VMsConstructors
auto 
EntireFieldVM::create(const std::vector<double>& r, const std::vector<std::pair<size_t, double>>& delims_r
						, const std::vector<double>& z, const std::vector<std::pair<size_t, double>>& delims_z
						, const size_t& areas_amount, const std::vector<area2D>& areas
						, const size_t& borders_amount, const std::vector<border2D>& borders) -> EntireFieldVM {
    assert(("r.size not equal to delims_r.size() - 1", r.size() - 1 == delims_r.size()));
    assert(("z.size not equal to delims_z.size() - 1", z.size() - 1 == delims_z.size()));
    assert(("areas_amount not equal to areas.size", areas_amount == areas.size()));
    assert(("borders_amount not equal to borders.size", borders_amount == borders.size()));
	return EntireFieldVM(r, delims_r, z, delims_z, areas, borders);
}

auto 
TimeMeshVM::create(const std::vector<double>& t, const std::vector<delimeters_info>& delims_t
                 , const std::string& time_scheme, const int8_t& time_basis) -> TimeMeshVM {
    assert(("t.size not equal to delims_t.size() - 1", t.size() - 1 == delims_t.size()));
    assert(("time basis should be 1, 2 or 3", 0 < time_basis && time_basis <= 3));
    return TimeMeshVM(t, delims_t, time_scheme, time_basis);
}

auto 
DirectTaskVM::create(uint16_t amount_of_additional_layers, double electric_current_density
                       , double induction_loop_radius, const EquationType& equation_type) -> DirectTaskVM {
    assert(("amount of additional layers must be non-negative", amount_of_additional_layers >= 0));
    assert(("electric current density must be positive", electric_current_density > 0.0));
    assert(("induction loop radius must be positive", induction_loop_radius > 0.0));
    return DirectTaskVM(amount_of_additional_layers, electric_current_density, induction_loop_radius, equation_type);
}

auto 
ReceiversVM::create(const std::vector<receiver>& receivers) -> ReceiversVM {
    for (const auto& receiver : receivers) assert(("Receiver radius must be positive", receiver[2] > 0.0));
    return ReceiversVM(receivers);
}

auto 
CurvedAnomalyFieldVM::create(size_t lines_x, size_t lines_y, size_t lines_z, 
                                 const std::vector<std::array<double, 3>>& points, 
                                 const std::vector<std::pair<size_t, double>>& delims_x, 
                                 const std::vector<std::pair<size_t, double>>& delims_y, 
                                 const std::vector<std::pair<size_t, double>>& delims_z, 
                                 const size_t& areas_amount, const std::vector<std::tuple<std::array<size_t, 6>, double, double, double>>& areas,
                                 const size_t& borders_amount, const std::vector<border3D>& borders) -> CurvedAnomalyFieldVM {
    assert(("Lines multiplication isn't equal to points amount", lines_x * lines_y * lines_z == points.size()));
    assert(("Lines x isn't correspond with delims_x", lines_x - 1 == delims_x.size()));
    assert(("Lines y isn't correspond with delims_y", lines_y - 1 == delims_y.size()));
    assert(("Lines z isn't correspond with delims_z", lines_z - 1 == delims_z.size()));
    assert(("Areas amount isn't equal with areas.size", areas_amount == areas.size()));
    assert(("Borders amount isn't equal with borders.size", borders_amount == borders.size()));
    return CurvedAnomalyFieldVM(lines_x, lines_y, lines_z, points, 
                                    delims_x, delims_y, delims_z, 
                                    areas_amount, areas,
                                    borders_amount, borders);
}


auto 
InverseTaskVM::create(const std::string& task_type
                    , double physical_parameter
                    , const std::vector<size_t>& geometric_parameters) -> InverseTaskVM {
    return InverseTaskVM(task_type, physical_parameter, geometric_parameters);
}

auto 
AnomalyVM::create(const size_t& lines_x, const size_t& lines_y, const size_t& lines_z
                , const std::vector<std::array<double, 3>>& points
                , const std::vector<std::pair<size_t, double>>& delims_x
                , const std::vector<std::pair<size_t, double>>& delims_y
                , const std::vector<std::pair<size_t, double>>& delims_z
                , const std::array<double, 3>& physical_parameters) -> AnomalyVM {
    assert(("Lines x should be on 1 less than delims_x", lines_x == delims_x.size() - 1));
    assert(("Lines y should be on 1 less than delims_y", lines_y == delims_y.size() - 1));
    assert(("Lines z should be on 1 less than delims_z", lines_z == delims_z.size() - 1));
    return AnomalyVM(lines_x, lines_y, lines_z, 
                     points, delims_x, delims_y, delims_z, 
                     physical_parameters);
}
#pragma endregion

#pragma region Readers
auto 
IO::read_entire_field(const std::string& path) -> EntireFieldVM {
    decltype(auto) read_logger = std::make_unique<FileLogger>();
    try {
        decltype(auto) read_path = SOLUTION_DIR + path;
        // Check file extinction.
        if (!std::filesystem::exists(read_path)) throw std::runtime_error("Can't find file " + read_path);
        std::ifstream fin(read_path);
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

        // Set axis information.
        std::vector<double_t> nodes_r;
        std::vector<delimeters_info> delims_r;
        set_axis_parameters(nodes_r, delims_r, content_lines[0], content_lines[1]);
        std::vector<double_t> nodes_z;
        std::vector<delimeters_info> delims_z;
        set_axis_parameters(nodes_z, delims_z, content_lines[2], content_lines[3]);

        // Set areas information.
        size_t areas_amount = std::stoull(content_lines[4]);
        std::vector<area2D> areas;
        for (size_t i(0); i < areas_amount; ++i) areas.push_back(set_area2D(content_lines[5 + i]));

        // Set borders information.
        size_t borders_amount = std::stoull(content_lines[5 + areas_amount]);
        std::vector<border2D> borders;
        for (size_t i(0); i < borders_amount; ++i) borders.push_back(set_border2D(content_lines[5 + areas_amount + 1 + i]));

        // Create VM.
        decltype(auto) VM = EntireFieldVM::create(nodes_r, delims_r, nodes_z, delims_z,
            areas_amount, areas, borders_amount, borders);            
        fin.close();
        return VM;
    }
    catch (const std::runtime_error& rterr) {
        read_logger->write_alert_message(std::string("Runtime error during reading area info file. ") + rterr.what());
    }
    catch (const std::exception&) {
        read_logger->write_alert_message("Unexpected failure during reading area info file.");
    }
    return EntireFieldVM::create({}, {}, {}, {}, 0, {}, 0, {});
}

auto 
IO::read_curved_anomaly_field(const std::string& path) -> CurvedAnomalyFieldVM {
    decltype(auto) read_logger = std::make_unique<FileLogger>();
    try {
        decltype(auto) read_path = SOLUTION_DIR + path;

        // Check file extinction.
        if (!std::filesystem::exists(read_path)) throw std::runtime_error("Can't find file " + read_path);
        std::ifstream fin(read_path);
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
                --i;
            }

        decltype(auto) data_iter = content_lines.begin();

        size_t lines_x = std::stoull(*data_iter); data_iter++;
        size_t lines_y = std::stoull(*data_iter); data_iter++;
        size_t lines_z = std::stoull(*data_iter); data_iter++;

        std::vector<point> points{}; set_points(data_iter, data_iter + lines_y * lines_z, points);

        std::vector<std::pair<size_t, double>> delims_x{}; set_axis_parameters(delims_x, data_iter);
        std::vector<std::pair<size_t, double>> delims_y{}; set_axis_parameters(delims_y, data_iter);
        std::vector<std::pair<size_t, double>> delims_z{}; set_axis_parameters(delims_z, data_iter);

        // Set areas information.
        size_t areas_amount = std::stoull(*data_iter); data_iter++;
        std::vector<std::tuple<std::array<size_t, 6>, double, double, double>> areas{}; auto end_areas = data_iter + areas_amount;
        while (data_iter != end_areas) areas.push_back(set_area3D(data_iter));

        // Set borders information.
        size_t borders_amount = std::stoull(*data_iter); data_iter++;
        std::vector<border3D> borders{}; auto end_borders = data_iter + borders_amount;
        while (data_iter != end_borders) borders.push_back(set_border3D(data_iter));
        
        decltype(auto) buff = CurvedAnomalyFieldVM::create(lines_x, lines_y, lines_z, points,
                                                               delims_x, delims_y, delims_z, 
                                                               areas_amount, areas,
                                                               borders_amount, borders);

        fin.close();
        return buff;
    }
    catch (const std::exception&) {
        read_logger->write_alert_message("Unexpected failure during reading area info file.");
    }
}

auto 
IO::read_time(const std::string& path) -> TimeMeshVM {
    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    try {
        decltype(auto) read_path = SOLUTION_DIR + path;

        if (!std::filesystem::exists(read_path)) throw std::runtime_error("Can't find file " + read_path);
        std::ifstream fin(read_path);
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
        std::vector<double_t> t;
        std::regex inline_template_1(R"(\d+(\.\d+)?)");
        auto begin = std::sregex_iterator(content_lines[0].begin(), content_lines[0].end(), inline_template_1);
        auto end = std::sregex_iterator();
        for (std::sregex_iterator i = begin; i != end; ++i) t.push_back(std::stod((*i).str()));
        std::vector<delimeters_info> infos;
        std::regex inline_template_2(R"((\d+)\s(\d+(\.\d+)?))");
        begin = std::sregex_iterator(content_lines[1].begin(), content_lines[1].end(), inline_template_2);
        end = std::sregex_iterator();
        for (std::sregex_iterator i = begin; i != end; ++i)
            infos.emplace_back(std::stoull((*i)[1].str()), std::stod((*i)[2].str()));
        std::string time_scheme = content_lines[2];
        int16_t basis(std::stoi(content_lines[3]));
        decltype(auto) VM = TimeMeshVM::create(t, infos, time_scheme, basis);
        fin.close();
        return VM;
    }
    catch (const std::runtime_error& rterr) {
        read_logger->write_alert_message(std::string("Runtime error during reading time info file. ") + rterr.what());
    }
    catch (const std::exception&) {
        read_logger->write_alert_message("Unexpected failure during reading time info file.");
    }
}

auto 
IO::read_direct_task_info(const std::string& path) -> DirectTaskVM {
    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    try {
        decltype(auto) read_path = SOLUTION_DIR + path;

        if (!std::filesystem::exists(read_path)) throw std::invalid_argument("Can't find file " + read_path);
        std::ifstream fin(read_path);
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
        EquationType et;
        if (content_lines[3] == "Elliptic") et = EquationType::Elliptic;
        else if (content_lines[3] == "Parabolic") et = EquationType::Parabolic;
        else throw std::runtime_error("Unexpected equation type: " + content_lines[0]);
        uint32_t lamt = std::stoul(content_lines[0]);
        double_t density = std::stod(content_lines[1]);
        double_t radius = std::stod(content_lines[2]);
        decltype(auto) VM = DirectTaskVM::create(lamt, density, radius, et);
        fin.close();
        return VM;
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
}

auto 
IO::read_inverse_task_info(const std::string& path) -> InverseTaskVM {
    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    try {
        decltype(auto) read_path = SOLUTION_DIR + path;

        if (!std::filesystem::exists(read_path)) throw std::invalid_argument("Can't find file " + read_path);
        std::ifstream fin(read_path);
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
        decltype(auto) iter = content_lines.begin();
        decltype(auto) task_type = *iter++;
        double phys = -DBL_MAX;
        std::vector<size_t> geom = set_geometry_parameters(iter);
        decltype(auto) VM = InverseTaskVM::create(task_type, phys, geom);
        fin.close();
        return VM;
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
}

auto 
IO::read_receivers(const std::string& path) -> ReceiversVM {
    std::unique_ptr<FileLogger> read_logger = std::make_unique<FileLogger>();
    try {
        decltype(auto) read_path = SOLUTION_DIR + path;


        if (!std::filesystem::exists(read_path)) throw std::invalid_argument("Can't find file " + read_path);
        std::ifstream fin(read_path);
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
        size_t receivers_amount = std::stoull(content_lines[0]);
        std::vector<receiver> receivs{};
        for (size_t i(0); i < receivers_amount; ++i) {
            if (content_lines[1 + i] == "") receivers_amount++;
            else receivs.push_back(set_receiver(content_lines[1 + i]));
        }
        decltype(auto) VM = ReceiversVM::create(receivs);
        fin.close();
        return VM;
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
}

auto 
IO::read_anomaly(const std::string& path) -> AnomalyVM {    
    decltype(auto) read_logger = std::make_unique<FileLogger>();
    try {
        decltype(auto) read_path = SOLUTION_DIR + path;

        // Check file extinction.
        if (!std::filesystem::exists(read_path)) throw std::runtime_error("Can't find file " + read_path);
        std::ifstream fin(read_path);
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
                --i;
            }

        decltype(auto) data_iter = content_lines.begin();

        size_t lines_x = std::stoull(*data_iter); data_iter++;
        size_t lines_y = std::stoull(*data_iter); data_iter++;
        size_t lines_z = std::stoull(*data_iter); data_iter++;

        std::vector<point> points{}; set_points(data_iter, data_iter + lines_y * lines_z, points);

        std::vector<std::pair<size_t, double>> delims_x{}; set_axis_parameters(delims_x, data_iter);
        std::vector<std::pair<size_t, double>> delims_y{}; set_axis_parameters(delims_y, data_iter);
        std::vector<std::pair<size_t, double>> delims_z{}; set_axis_parameters(delims_z, data_iter);

        decltype(auto) p_params = set_physics_data(data_iter);

        return AnomalyVM::create(lines_x, lines_y, lines_z,
                                 points, delims_x, delims_y, delims_z,
                                 p_params);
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
    return AnomalyVM::create({}, {}, {},
        {}, {}, {}, {},
        {});
}
#pragma endregion

auto 
IO::convert_to_curved_anomaly_vm(const EntireFieldVM& ef_vm, const AnomalyVM& a_vm) -> CurvedAnomalyFieldVM {
    double x_min = -1.0 * ef_vm.r().back() / sqrt(2.0); double x_max = ef_vm.r().back() / sqrt(2.0);
    double y_min = -1.0 * ef_vm.r().back() / sqrt(2.0); double y_max = ef_vm.r().back() / sqrt(2.0);
    double z_min = ef_vm.z().front(); double z_max = ef_vm.z().back();

    decltype(auto) anomaly_points_xy_amount = a_vm.lines_x() * a_vm.lines_y();
    decltype(auto) anomaly_points_xz_amount = a_vm.lines_x() * a_vm.lines_z();
    decltype(auto) anomaly_points_yz_amount = a_vm.lines_y() * a_vm.lines_z();

    double anomaly_z_min(DBL_MAX); double anomaly_z_max(-DBL_MAX);
    assert(("Impossible to divide points amount on xy surface.", a_vm.points().size() % anomaly_points_xy_amount == 0));
    decltype(auto) xy_lines_amount = a_vm.points().size() / anomaly_points_xy_amount;

    // Find min and max z values.
    for (auto it = a_vm.points().begin(); it != a_vm.points().begin() + anomaly_points_xy_amount; it++)
        if (anomaly_z_min > (*it)[2]) anomaly_z_min = (*it)[2];
    for (auto it = a_vm.points().begin() + (xy_lines_amount - 1) * anomaly_points_xy_amount; it != a_vm.points().end(); it++)
        if (anomaly_z_max < (*it)[2]) anomaly_z_max = (*it)[2];
    
    // Check that anomaly lays inside one field and return it's indexes.
    std::pair<size_t, size_t> field_indexes;
    for (auto it = ef_vm.z().begin(); it != ef_vm.z().end() - 1; it++) {
        if (((*it < anomaly_z_min) && (anomaly_z_min < *(it + 1))) ^
            ((*it < anomaly_z_max) && (anomaly_z_max < *(it + 1))))
            throw std::exception("Anomaly not lays inside only one field");

        if (*it < anomaly_z_min && anomaly_z_max < *(it + 1)) {
            field_indexes.first = it - ef_vm.z().begin();
            field_indexes.second = it - ef_vm.z().begin() + 1;
            break;
        }
    }




}