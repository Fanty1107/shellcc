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
	Ram get_ram(const std::string& content){
		//TODO:
	}

	std::string get_os_name(const std::string &content){
		std::map<std::string, std::string> m = Utils::string_to_map(content, '=');
		std::string os_name = Utils::remove(m["NAME"], '"');
		return os_name;
	}
}
