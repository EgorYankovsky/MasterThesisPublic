#pragma once
#include <string>
#include <regex>
#include <filesystem>

#include <iostream>

#include "IOImport.h"
#include "Include/ViewModels.h"

namespace IO {

	const std::string _default_entire_field_path = "Data\\Input\\InitialParameters\\Test2DMesh.txt";
	const std::string _default_curved_anomaly_field_path = "Data\\Input\\InitialParameters\\Anomalies\\TestCurved3DMesh.txt";
	const std::string _default_default_anomaly_field_path = "";
	const std::string _default_time_path = "Data\\Input\\TimeMesh.txt";
	const std::string _default_direct_task_path = "Data\\Input\\DirectTaskInfo.txt";
	const std::string _default_inverse_task_path = "Data\\Input\\GeometryInverseTaskInfo.txt";
	const std::string _default_physics_inverse_task_path = "Data\\Input\\PhysicsInverseTaskInfo.txt";
	const std::string _default_receivers_path = "Data\\Input\\Receivers.txt";

	const std::string _test_anomaly = "Data\\Input\\SyntheticParameters\\Anomalies\\AnomalyTest.txt";

	namespace {
		constexpr double kmu0 = 1.256637061 * 1e-6;

		void 
		set_axis_parameters(std::vector<double_t>& nodes_axis, std::vector<delimeters_info>& nodes_axis_infos,
							std::string& message_for_nodes, std::string& message_for_infos) {

			std::regex inline_template_1(R"(-\d+(\.\d+)|\d+(\.\d+)?)");
			auto begin = std::sregex_iterator(message_for_nodes.begin(), message_for_nodes.end(), inline_template_1);
			auto end = std::sregex_iterator();
			for (std::sregex_iterator i = begin; i != end; ++i) nodes_axis.push_back(std::stod((*i).str()));

			std::regex inline_template_2(R"((\d+)\s(\d+(\.\d+)?))");
			begin = std::sregex_iterator(message_for_infos.begin(), message_for_infos.end(), inline_template_2);
			end = std::sregex_iterator();
			for (std::sregex_iterator i = begin; i != end; ++i)
				nodes_axis_infos.emplace_back(std::stoull((*i)[1].str()), std::stod((*i)[2].str()));
		}
		
		auto 
		set_area2D(const std::string& message) -> area2D {
			std::regex line_regex(R"((\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s(mu0|\d+\.\d+?)\s(\d+\.\d+?)\s(\d+\.\d+?))");
			std::smatch match;
			std::regex_search(message, match, line_regex);
			std::array<size_t, 4> arr = { std::stoull(match[1].str()), std::stoull(match[2].str()),
										  std::stoull(match[3].str()), std::stoull(match[4].str()) };	
			return area2D{ arr, match[5].str() == "mu0" ? kmu0 : std::stod(match[5].str()),
						   std::stod(match[6].str()), std::stod(match[7].str() + match.suffix().str()) };
		}

		auto 
		set_border2D(const std::string& message) -> border2D {
			std::regex line_regex(R"((\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+))");
			std::smatch match;
			std::regex_search(message, match, line_regex);
			std::array<size_t, 4> arr = { std::stoull(match[3].str()), std::stoull(match[4].str()),
										  std::stoull(match[5].str()), std::stoull(match[6].str()) };
			return border2D{ std::stoull(match[1].str()), std::stoull(match[2].str()), arr[0], arr[1], arr[2], arr[3] };
		}

		auto 
		set_receiver(const std::string& content) -> receiver {
			std::vector<double_t> values;
			std::regex inline_template_1(R"([+-]?\d+\.\d+[eE][+-]?\d+)");
			auto begin = std::sregex_iterator(content.begin(), content.end(), inline_template_1);
			auto end = std::sregex_iterator();
			for (std::sregex_iterator i = begin; i != end; ++i) values.push_back(std::stod((*i).str()));
			return receiver { values[0], values[1], values[2] };
		}
	
		void 
		set_axis_parameters(std::vector<delimeters_info>& nodes_axis_infos,
							std::vector<std::string>::iterator& iter) {
			std::regex inline_template_2(R"((\d+)\s(\d+(\.\d+)?))");
			auto begin = std::sregex_iterator((*iter).begin(), (*iter).end(), inline_template_2);
			auto end = std::sregex_iterator();
			for (std::sregex_iterator i = begin; i != end; ++i)
				nodes_axis_infos.emplace_back(std::stoull((*i)[1].str()), std::stod((*i)[2].str()));
			iter++;
		}

		auto
		set_points(std::vector<std::string>::iterator& begin
				 , const std::vector<std::string>::iterator& end
				 , std::vector<point>& points) {
			std::regex pattern(R"(\s*(-?\d+(?:\.\d+)?)\s+(-?\d+(?:\.\d+)?)\s+(-?\d+(?:\.\d+)?\s*))");
			std::regex pattern1(R"((-?\d+(?:\.\d+)?)\s(-?\d+(?:\.\d+)?)\s(-?\d+(?:\.\d+)?))");
			while (begin != end) {
				std::vector<std::string> lines{};
				auto begin0 = std::sregex_iterator((*begin).begin(), (*begin).end(), pattern);
				auto end0 = std::sregex_iterator();
				for (std::sregex_iterator i = begin0; i != end0; i++) lines.push_back((*i).str());
				for (const auto& line : lines) {
					std::smatch match;
					std::regex_search(line, match, pattern1);
					points.push_back(point{ std::stod(match[1]), std::stod(match[2]), std::stod(match[3]) });
				}
				begin++;
			}
		}
	
		auto 
		set_area3D(std::vector<std::string>::iterator& iter) -> std::tuple<std::array<size_t, 6>, double, double, double> {
			std::regex line_regex(R"((\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s*(\d+)\s+(mu0|\d+\.\d+)\s+(\d+\.\d+)\s+(\d+\.\d+)\s*)");
			std::smatch match; std::regex_search(*iter, match, line_regex);
			std::array<size_t, 6> arr = { std::stoull(match[1].str()), std::stoull(match[2].str()),
										  std::stoull(match[3].str()), std::stoull(match[4].str()),
										  std::stoull(match[5].str()), std::stoull(match[6].str()) };
			iter++;
			return std::tuple<std::array<size_t, 6>, double, double, double>
						 { arr, match[7].str() == "mu0" ? kmu0 : std::stod(match[7].str()),
						   std::stod(match[8].str()), std::stod(match[9].str()) };
		}
		
		auto 
		set_border3D(std::vector<std::string>::iterator& iter) -> border3D {
			std::regex line_regex(R"((\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+))");
			std::smatch match;
			std::regex_search(*iter, match, line_regex);
			std::array<size_t, 6> arr = { std::stoull(match[3].str()), std::stoull(match[4].str()),
										  std::stoull(match[5].str()), std::stoull(match[6].str()),
										  std::stoull(match[7].str()), std::stoull(match[8].str()) };
			iter++;
			return border3D{ std::stoull(match[1].str()), std::stoull(match[2].str()), 
										 arr[0], arr[1], arr[2], arr[3], arr[4], arr[5] };
		}
	
		auto
		set_geometry_parameters(std::vector<std::string>::iterator& iter) -> std::vector<size_t> {
			std::regex line_regex(R"((\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+))");
			std::smatch match;
			std::regex_search(*iter, match, line_regex);
			iter++;
			return std::vector<size_t> {std::stoull(match[1]), std::stoull(match[2]), std::stoull(match[3])
									  , std::stoull(match[4]), std::stoull(match[5]), std::stoull(match[6])};
		}
	
		auto
		set_physics_data(std::vector<std::string>::iterator& iter) -> std::array<double, 3> {
			std::regex line_regex(R"((mu0|\d+\.\d+?)\s(\d+\.\d+?)\s(\d+\.\d+?))");
			std::smatch match;
			std::regex_search(*iter, match, line_regex);
			std::array<double, 3> arr = { match[1].str() == "mu0" ? kmu0 : std::stod(match[1].str()), 
										  std::stod(match[2].str()), std::stod(match[3].str())};
			iter++;
			return arr;
		}

		auto
		set_physics_parameters(std::vector<std::string>::iterator& iter) -> std::pair<double, std::vector<size_t>> {
			std::regex line_regex(R"((\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+)\s(\d+\.\d+?))");
			std::smatch match;
			std::regex_search(*iter, match, line_regex);
			iter++;
			return std::pair<double, std::vector<size_t>> { std::stod(match[7])
														, { std::stoull(match[1]), std::stoull(match[2]), std::stoull(match[3])
														  , std::stoull(match[4]), std::stoull(match[5]), std::stoull(match[6]) }};
		}
	}

	IO_API auto read_entire_field(const std::string&) -> EntireFieldVM;
	inline IO_API auto read_entire_field() -> EntireFieldVM { return read_entire_field(_default_entire_field_path); };
	
	inline IO_API auto read_default_anomaly_field(const std::string&) { throw std::exception("Not implemented"); }
	inline IO_API auto read_default_anomaly_field() { throw std::exception("Not implemented"); }
	
	IO_API auto read_curved_anomaly_field(const std::string&) -> CurvedAnomalyFieldVM;
	inline IO_API auto read_curved_anomaly_field() -> CurvedAnomalyFieldVM { return read_curved_anomaly_field(_default_curved_anomaly_field_path); }
	
	IO_API auto read_time(const std::string&) -> TimeMeshVM;
	inline IO_API auto read_time() -> TimeMeshVM { return read_time(_default_time_path); }
	
	IO_API auto read_direct_task_info(const std::string&) -> DirectTaskVM;
	inline IO_API auto read_direct_task_info() -> DirectTaskVM { return read_direct_task_info(_default_direct_task_path); }
	
	[[maybe_unused]]
	IO_API auto read_inverse_task_info(const std::string&) -> InverseTaskVM;
	[[maybe_unused]]
	inline IO_API auto read_inverse_task_info() -> InverseTaskVM { return read_inverse_task_info(_default_inverse_task_path); }
	
	IO_API auto read_receivers(const std::string&) -> ReceiversVM;
	inline IO_API auto read_receivers() -> ReceiversVM { return read_receivers(_default_receivers_path); }

	IO_API auto read_anomaly(const std::string&) -> AnomalyVM;

	IO_API auto convert_to_curved_anomaly_vm(const EntireFieldVM&, const AnomalyVM&) -> CurvedAnomalyFieldVM;
}