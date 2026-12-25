#pragma once
#include <filesystem>
#include <functional>
#include <optional>
#include <string>
#include <vector>

typedef unsigned long int ulong;

namespace Utils {
	struct Ram{
		ulong total;
		ulong free;
		ulong available;
	};
	std::optional<std::string> read_line(const std::function<void()>& print_cwd);
	std::vector<std::string> tokenizer(std::string);
	//TODO: make all this functions
	std::string read_sys_file(const std::filesystem::path&);
	std::string get_cpu_name(const std::string& content);
	std::string get_gpu_name(const std::string& content);
	Ram get_ram(const std::string& content);
}
