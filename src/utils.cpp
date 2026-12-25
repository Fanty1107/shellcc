#include <iostream>

#include "utils.hpp"


namespace Utils {
	std::optional<std::string> read_line(const std::function<void()>& print_cwd){
		if (print_cwd) {
			print_cwd();
		}
		std::string line{};
		if (!std::getline(std::cin, line)) {
        	if (std::cin.eof()) {
           // 	std::cout << "[EXIT]" << '\n';
        	} else {
            	std::cout << "[ERROR]: GetLine failed" << '\n';
        	}
        	return std::nullopt;
    	}
    	return line;
	}
	std::vector<std::string> tokenizer(std::string args_in_str) {
    	std::vector<std::string> args_vec;
    	std::string buffer;

    	for (unsigned char ch : args_in_str) {
        	if (std::isspace(ch)) {
            	if (!buffer.empty()) {
                	args_vec.push_back(std::move(buffer));
                	buffer.clear();
            	}
        	} else {
            	buffer.push_back(static_cast<char>(ch));
        	}
    	}

    	if (!buffer.empty()) {
        	args_vec.push_back(std::move(buffer));
    	}

    	return args_vec;
	}
	std::string read_sys_file(const std::filesystem::path&){

	}
}
