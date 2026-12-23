#pragma once
#include <optional>
#include <string>
#include <vector>

namespace Utils {
	std::optional<std::string> read_line();
	std::vector<std::string> tokenizer(std::string&);
}
