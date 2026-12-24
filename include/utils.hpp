#pragma once
#include <functional>
#include <optional>
#include <string>
#include <vector>

namespace Utils {
	std::optional<std::string> read_line(const std::function<void()>& print_cwd);
	std::vector<std::string> tokenizer(std::string);
}
