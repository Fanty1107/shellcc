#pragma once
#include <filesystem>
#include <string>

typedef unsigned long int ulong;


namespace Sys {
	constexpr std::string_view gpu_path =  "/proc/driver/nvidia/gpus/0000:07:00.0/information";
	constexpr std::string_view cpu_path = "/proc/cpuinfo";
	constexpr std::string_view ram_path = "/proc/meminfo";
	constexpr std::string_view os_info = "/etc/os-release";
	struct Ram{
		ulong total;
		ulong free;
		ulong available;

		Ram(const std::string& m_total, const std::string& m_free, const std::string& m_available);
	};
	std::string remove_kB(const std::string& mem);
	std::string read_file(const std::filesystem::path&);
	std::string get_cpu_name(const std::string& content);
	std::string get_gpu_name(const std::string& content);
	std::string get_os_name(const std::string& content);
	Ram get_ram(const std::string& content);
}
