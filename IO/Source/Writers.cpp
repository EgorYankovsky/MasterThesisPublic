#include "pch.h"
#include "Include/Writers.h"

void 
IO::write_mesh(std::shared_ptr<ISpaceMesh> mesh, const std::string& path) {
	decltype(auto) log = std::make_shared<FileLogger>();
	try {
		std::filesystem::path write_path = SOLUTION_DIR + path;
		
		if (!std::filesystem::exists(write_path))
			throw std::runtime_error("Can't find path");

		if (!std::filesystem::is_directory(write_path))
			throw std::runtime_error("It must directory be as parameter for output");

		std::ofstream fout;
		
		// write points.
		{
			write_path.append(_points);
			fout.open(write_path);
			decltype(auto) points = mesh->points_to_write();
			decltype(auto) points_amount = points.size();
			fout << "[Total points: " << points_amount << " ]\n";
			for (const auto& point : points) {
				for (const auto& coord : point) {
					if (coord >= 0) fout << " ";
					fout << std::scientific << std::setprecision(15) << coord << " ";
				}
				fout << std::endl;
			}
			write_path.remove_filename();
			fout.close();
		}
		
		// write elements.
		{
			write_path.append(_elements);
			fout.open(write_path);
			decltype(auto) elements = mesh->elements_to_write();
			decltype(auto) elements_amount = elements.size();
			fout << "[Total elements: " << elements_amount << " ]\n";
			for (const auto& element : elements) {
				for (const auto& index : element.first) fout << index << " ";
				fout << std::scientific << std::setprecision(15) << element.second[0] << " "
																 << element.second[1] << " "
																 << element.second[2] << std::endl;
			}
			write_path.remove_filename();
			fout.close();
		}

		// write borders.
		{
			write_path.append(_borders);
			fout.open(write_path);
			decltype(auto) borders = mesh->borders_to_write();
			decltype(auto) borders_amount = borders.size();
			fout << "[Total borders: " << borders_amount << " ]\n";
			for (const auto& border : borders) {
				for (const auto& index : border) fout << index << " ";
				fout << std::endl;
			}
			write_path.remove_filename();
			fout.close();
		}

		// write edges.
		{
			try {
				write_path.append(_edges);
				fout.open(write_path);
				decltype(auto) edges = mesh->edges_to_write();
				decltype(auto) edges_amount = edges.size();
				fout << "[Total edges: " << edges_amount << " ]\n";
				for (const auto& edge : edges) {
					for (const auto& index : edge) fout << index << " ";
					fout << std::endl;
				}
				write_path.remove_filename();
				fout.close();
			}
			catch (const std::exception& ex) {
				log->write_warning_message("Failed to write edges for mesh");
			}
		}
	}
	catch (const std::exception& ex) {
		log->write_alert_message("Failed to write mesh. " + std::string(ex.what()));
	}
}

void 
IO::write_weghts(std::shared_ptr<INumericalMethod> method, const std::string& path) {
	decltype(auto) log = std::make_shared<FileLogger>();
	try {
		std::filesystem::path write_path = SOLUTION_DIR + path;

		if (!std::filesystem::exists(write_path))
			throw std::runtime_error("Can't find file.");

		if (!std::filesystem::is_directory(write_path))
			throw std::runtime_error("It must be directory as parameter for output");

		std::ofstream fout;
		decltype(auto) weights = method->get_solution();
		decltype(auto) ts = method->get_time_mesh();
		decltype(auto) times = ts->times();
		
		if (weights.size() != times.size()) throw std::exception("Sizes of weight and time mesh aren't equal");

		std::string file_name;
		for (size_t i(0); i < weights.size(); ++i) {
			file_name = "solution" + std::to_string(i) + ".txt";
			write_path.append(file_name);
			fout.open(write_path);
			fout << std::scientific << std::setprecision(15) << "[Time " << times[i] << "]\n";
			for (size_t ii(0); ii < weights[i].get_size(); ++ii)
				fout << std::scientific << std::setprecision(15) << weights[i](ii) << std::endl;
			write_path.remove_filename();
			fout.close();
		}
	}
	catch (const std::exception& ex) {
		log->write_alert_message("Failed to write weights. " + std::string(ex.what()));
	}
}

void 
IO::write_measures(const std::vector<std::vector<std::array<double, 5>>>& measures,
				   const std::string& path) {
	decltype(auto) log = std::make_shared<FileLogger>();
	try {
		std::filesystem::path write_path = SOLUTION_DIR + path;

		if (!std::filesystem::exists(write_path))
			throw std::runtime_error("Can't find file.");

		if (!std::filesystem::is_directory(write_path))
			throw std::runtime_error("It must be file as parameter for output");

		std::ofstream fout;
		// For each receiver.
		for (size_t i(0); i < measures[0].size(); ++i) {
			write_path.append("receiver" + std::to_string(i) + ".txt");
			fout.open(write_path);
			fout << "[Time |X-comp| |Y-comp| |Z-comp| Module]\n";

			// For each time.
			for (size_t j(0); j < measures.size(); ++j) {
				fout << std::scientific << std::setprecision(15) << measures[j][i][0] << " "
					 << abs(measures[j][i][1]) << " " << abs(measures[j][i][2]) 
					 << " " << abs(measures[j][i][3]) << " " << abs(measures[j][i][4]) << std::endl;
			}
			fout.close();
			write_path.remove_filename();
		} 
	}
	catch (const std::exception& ex) {
		log->write_alert_message("Failed to write measures. " + std::string(ex.what()));
	}
}