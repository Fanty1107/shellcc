#include <iostream>

#include "utils.hpp"


namespace Utils {
	std::optional<std::string> read_line(){
		std::string line{};
		if (!std::getline(std::cin, line)) {
        	if (std::cin.eof()) {
            	std::cout << "[EXIT]" << '\n';
        	} else {
            	std::cout << "[ERROR]: GetLine failed" << '\n';
        	}
        	return std::nullopt;
    	}
    	return line;
	}
	std::vector<std::string> tokenizer(std::string&);
}
