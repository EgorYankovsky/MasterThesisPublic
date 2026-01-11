#include "pch.h"
#include "Include/TasksInfoReader.h"

auto 
TasksIO::read_direct_task_info(const std::string& file_path) -> DirectTaskBuffer {
	decltype(auto) flgr = std::make_shared<FileLogger>();
	try {
		if (!std::filesystem::exists(file_path)) throw std::runtime_error("Can't find file " + file_path);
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
		for (size_t i(0); i < content_lines.size(); ++i)
			if (content_lines[i].size() == 0) {
				for (size_t j(i); j < content_lines.size() - 1; ++j)
					std::swap(content_lines[j], content_lines[j + 1]);
				content_lines.pop_back();
			}
		
		decltype(auto) content_iter = content_lines.begin();

		size_t amount_of_additional_layers = std::stoull(*content_iter++);
		double_t electric_current_density = std::stod(*content_iter++);
		double_t induction_loop_radius = std::stod(*content_iter++);

		return DirectTaskBuffer(amount_of_additional_layers
							  , electric_current_density
							  , induction_loop_radius);
	}
	catch (const std::runtime_error& rterr) {
		flgr->write_alert_message(std::string("Runtime error during reading area info file. ") + rterr.what());
	}
	catch (const std::exception&) {
		flgr->write_alert_message("Unexpected failure during reading area info file.");
	}
}

auto 
TasksIO::read_inverse_task_info(const std::string& file_path) -> InverseTaskBuffer {
	return InverseTaskBuffer();
}

auto
TasksIO::read_receivers_info(const std::string& file_path) -> ReceiversBuffer {

	auto test_pws = []() -> bool {
		STARTUPINFOA si = { sizeof(STARTUPINFOA) };
		PROCESS_INFORMATION pi = { 0 };
		std::string cmd = "powershell.exe -Command \"$PSVersionTable.PSVersion.Major\"";
		if (CreateProcessA(NULL, (LPSTR)cmd.c_str(), NULL, NULL,
			FALSE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
			WaitForSingleObject(pi.hProcess, 3000);
			DWORD exitCode;
			GetExitCodeProcess(pi.hProcess, &exitCode);
			CloseHandle(pi.hProcess);
			CloseHandle(pi.hThread);
			return (exitCode != STILL_ACTIVE);
		}
		return false;
		};

	auto select_points = [](std::vector<receiver>& receivers
						  , std::vector<std::string>::iterator& content_iter) {
			std::regex pattern(R"([+-]?\d+\.\d+E[+-]\d+)");
			auto begin = std::sregex_iterator(content_iter->begin(), content_iter->end(), pattern);
			auto end = std::sregex_iterator();
			for (std::sregex_iterator i = begin; i != end;) 
				receivers.push_back(receiver{ std::stod(i++->str()),
											  std::stod(i++->str()), 
											  std::stod(i++->str())});
			content_iter++;
		};

	decltype(auto) flgr = std::make_shared<FileLogger>();
	decltype(auto) clgr = std::make_shared<ConsoleLogger>();
	try {
		if (!test_pws())
			throw std::exception("Powershell test execution failed. Fill Receivers.txt by yourself or install script runner.");
		std::string file_to_read = file_path;
		while (!std::filesystem::exists(file_path) || std::filesystem::is_empty(file_path)) {
			std::ostringstream oss;
			oss << "Failed to read " << file_path << "\n";
			if (file_to_read != _default_receivers_info_path) {
				oss << "Input file set as default: " << _default_receivers_info_path << "\n";
				file_to_read = _default_receivers_info_path;
			}
			oss << "Receivers generation script started." << "\n";
			clgr->write_warning_message(oss.str());
			decltype(auto) cmd_to_run = _command_name + " " + _pws_script_location;
			system(cmd_to_run.c_str());
		}
		std::ifstream fin(file_to_read);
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
		for (size_t i(0); i < content_lines.size(); ++i)
			if (content_lines[i].size() == 0) {
				for (size_t j(i); j < content_lines.size() - 1; ++j)
					std::swap(content_lines[j], content_lines[j + 1]);
				content_lines.pop_back();
			}

		decltype(auto) content_iter = content_lines.begin();
		size_t receivers_amount = std::stoull(*content_iter++);
		std::vector<receiver> receivers{};
		while (content_iter != content_lines.end()) select_points(receivers, content_iter);

		return ReceiversBuffer(receivers_amount, receivers);
	}
	catch (const std::runtime_error& rterr) {
		flgr->write_alert_message(std::string("Runtime error during reading area info file. ") + rterr.what());
	}
	catch (const std::exception&) {
		flgr->write_alert_message("Unexpected failure during reading area info file.");
	}
	return ReceiversBuffer();
}

auto 
TasksIO::read_direct_task_info() -> DirectTaskBuffer {
	return DirectTaskBuffer();
}

auto 
TasksIO::read_inverse_task_info() -> InverseTaskBuffer {
	return InverseTaskBuffer();
}

auto 
TasksIO::read_receivers_info() -> ReceiversBuffer {
	return ReceiversBuffer();
}