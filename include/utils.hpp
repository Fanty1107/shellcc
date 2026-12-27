#pragma once
#include <functional>
#include <map>
#include <optional>
#include <string>
#include <vector>

typedef unsigned long int ulong;

namespace Utils {
	std::optional<std::string> read_line(const std::function<void()>& print_cwd);
	std::vector<std::string> tokenizer(std::string);
	std::map<std::string, std::string> string_to_map(const std::string& content, char delimeter);
	std::string_view trim(std::string_view sv);
	std::string remove(const std::string& word ,char c);
	ulong kb_to_GiB(ulong kb);
}
