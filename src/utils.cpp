#include <iostream>
#include <sstream>
#include <string_view>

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
	std::string_view trim(std::string_view sv) {
    	constexpr std::string_view ws = " \t\r\n";
    	const auto start = sv.find_first_not_of(ws);
    		if (start == std::string_view::npos) {
        		return {};
    		}
    	const auto end = sv.find_last_not_of(ws);

    	return sv.substr(start, end - start + 1);
	}
	std::map<std::string, std::string> string_to_map(const std::string &content, char delimeter){
		std::map<std::string, std::string> m_result{};
		std::istringstream iss(content);
		std::string line;
		while (std::getline(iss, line)) {
        	const auto colon = line.find(delimeter);
        		if (colon == std::string::npos) {
            		continue;
            	}
        	const std::string_view key = trim(std::string_view(line).substr(0, colon));
        	const std::string_view value = trim(std::string_view(line).substr(colon + 1));

        	if (!key.empty()) {
            	m_result[std::string(key)] = std::string(value);
        	}
    	}
		return m_result;
	}
	std::string remove(const std::string& word, char c){
		std::string r_str;
		for (size_t i = 0; i < word.size(); ++i) {
			if (word[i] == c) {
				continue;	
			}	
			r_str.push_back(word[i]);
		}
		return r_str;
	}
	ulong kb_to_GiB(ulong kb){
		return (kb * 1000.0) / (1024.0 * 1024.0 * 1024.0);	
	}
}
