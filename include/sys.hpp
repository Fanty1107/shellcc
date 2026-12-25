#pragma once
#include <filesystem>
#include <string>

typedef unsigned long int ulong;

namespace Sys {
	struct Ram{
		ulong total;
		ulong free;
		ulong available;
	};
	std::string read_file(const std::filesystem::path&);
	std::string get_cpu_name(const std::string& content);
	std::string get_gpu_name(const std::string& content);
	Ram get_ram(const std::string& content);
}
