#include "pch.h"
#include "Include/TasksInfoReader.h"

auto 
TasksIO::read_direct_task_info(const std::string& file_path) -> DirectTaskBuffer {
	return DirectTaskBuffer();
}

auto 
TasksIO::read_inverse_task_info(const std::string& file_path) -> InverseTaskBuffer {
	return InverseTaskBuffer();
}

auto TasksIO::cpp_govno() -> int {
	return -1;
}


auto TASKS_API
TasksIO::read_receivers_info(const std::string& file_path) -> ReceiversBuffer {
	//decltype(auto) flgr = std::make_shared<FileLogger>();
	//decltype(auto) clgr = std::make_shared<ConsoleLogger>();
	try {
		std::string file_to_read = file_path;
		while (!std::filesystem::exists(file_path) || std::filesystem::is_empty(file_path)) {
			std::ostringstream oss;
			oss << "Failed to read " << file_path << "\n";
			if (file_to_read != _default_receivers_info_path) {
				oss << "Input file set as default: " << _default_receivers_info_path << "\n";
				file_to_read = _default_receivers_info_path;
			}
			oss << "Receivers generation script started." << "\n";
			//clgr->write_warning_message(oss.str());
			system(_pws_script_location.c_str());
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


	}
	catch (const std::runtime_error& rterr) {
		//flgr->write_alert_message(std::string("Runtime error during reading area info file. ") + rterr.what());
	}
	catch (const std::exception&) {
		//flgr->write_alert_message("Unexpected failure during reading area info file.");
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