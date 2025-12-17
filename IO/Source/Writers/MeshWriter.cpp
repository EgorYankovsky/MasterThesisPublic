#include "pch.h"
#include "../../Include/Writers/MeshWriter.h"

void MeshWriter::write(const std::string& path) const {
	decltype(auto) lgr = std::make_shared<FileLogger>();
	try {
		std::ofstream fout;

		// writing points.
		{
			std::filesystem::path p = path + "points.txt";
			fout.open(p);
			if (!fout.is_open()) {
				decltype(auto) parent = std::filesystem::absolute(p).parent_path();
				std::filesystem::create_directory(parent);
				fout.open(p);
			}
			decltype(auto) points = _mesh->points_to_write();
			fout << "[Points amount] " << points.size() << std::endl;
			for (const auto& pnt : points)
				fout << std::scientific << std::setprecision(15) << pnt[0] << " " << pnt[1] << " " << pnt[2] << std::endl;
			fout.close();
		}

		// writing edges.
		{
			std::filesystem::path p = path + "edges.txt";
			fout.open(p);
			if (!fout.is_open()) {
				decltype(auto) parent = std::filesystem::absolute(p).parent_path();
				std::filesystem::create_directory(parent);
				fout.open(p);
			}
			decltype(auto) edges = _mesh->edges_to_write();
			fout << "[Edges amount] " << edges.size() << std::endl;
			for (const auto& edg : edges)
				fout << edg[0] << " " << edg[1] << std::endl;
			fout.close();
		}

		// writing elements.
		{
			std::filesystem::path p = path + "elements.txt";
			fout.open(p);
			if (!fout.is_open()) {
				decltype(auto) parent = std::filesystem::absolute(p).parent_path();
				std::filesystem::create_directory(parent);
				fout.open(p);
			}
			decltype(auto) elements = _mesh->elements_to_write();
			fout << "[Elements amount] " << elements.size() << std::endl;
			for (const auto& elmt : elements) {
				std::ostringstream oss;
				for (const auto& index : elmt.first) oss << index << " ";
				for (const auto& value : elmt.second) oss << value << " "; oss << std::endl;
				fout << oss.str();
			}
			fout.close();
		}
		
		// writing borders.
		{
			std::filesystem::path p = path + "borders.txt";
			fout.open(p);
			if (!fout.is_open()) {
				decltype(auto) parent = std::filesystem::absolute(p).parent_path();
				std::filesystem::create_directory(parent);
				fout.open(p);
			}

			decltype(auto) borders = _mesh->borders_to_write();
			fout << "[Borders amount] " << borders.size() << std::endl;
			for (const auto& brdr : borders) {
				for (const auto& val : brdr) fout << val << " "; 
				fout << std::endl;
			}
			fout.close();
		}
	}
	catch (const std::exception& ex) {
		decltype(auto) exb = ex.what();
		lgr->write_warning_message("Unexpected exception:\n" + std::string(ex.what()));
	}
}