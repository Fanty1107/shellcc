#include <fstream>
#include <iostream>

#include "sys.hpp"

#include "utils.hpp"

namespace Sys{	
	std::string read_file(const std::filesystem::path& path){
			std::ifstream file(path);
			if (!file.is_open()) {
				std::cerr << "FILE is not opened\n";
				return std::string{};
			}
			std::string buffer((std::istreambuf_iterator<char>(file)),
                        	std::istreambuf_iterator<char>());
        	if (buffer.empty()) {
        		std::cerr << "Could not read file: " << path << std::endl;
        		return std::string{};
        	}
        	return buffer;
	}
	std::string get_cpu_name(const std::string& content){
		//search the first |model name : {cpu name}\n|
		std::map<std::string, std::string> m = Utils::string_to_map(content, ':');
		return m["model name"];
	}
	std::string get_gpu_name(const std::string& content){
		std::map<std::string, std::string> m = Utils::string_to_map(content, ':');
		return m["Model"];
	}
	std::string remove_kB(const std::string& mem){
		std::string cut_mem{};
		for (size_t i = 0; i < mem.size(); ++i) {
			if (mem[i] == ' ') {
				break;	
			}	
			cut_mem.push_back(mem[i]);
		}
		return cut_mem;
	}
	Ram::Ram(const std::string& m_total, const std::string& m_free, const std::string& m_available){
		total = std::stoi(m_total);
		free = std::stoi(m_free);
		available = std::stoi(m_available);
	}
	Ram get_ram(const std::string& content){
		std::map<std::string, std::string> m = Utils::string_to_map(content, ':');
		std::string mem_total = remove_kB(m["MemTotal"]);
		std::string mem_free = remove_kB(m["MemFree"]);
		std::string mem_available = remove_kB(m["MemAvailable"]);

		return Ram(mem_total, mem_free, mem_available);
	}

	std::string get_os_name(const std::string &content){
		std::map<std::string, std::string> m = Utils::string_to_map(content, '=');
		std::string os_name = Utils::remove(m["NAME"], '"');
		return os_name;
	}
}
