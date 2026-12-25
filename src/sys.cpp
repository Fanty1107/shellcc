#include <fstream>
#include <iostream>

#include "sys.hpp"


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
}
