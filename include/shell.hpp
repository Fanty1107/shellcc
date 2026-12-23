#pragma once

#include <filesystem>
#include <vector>

class Shell {
public:
	Shell();
	Shell(std::vector<std::string>);
	Shell(Shell &&) = default;
	Shell(const Shell &) = delete;
	Shell &operator=(Shell &&) = default;
	Shell &operator=(const Shell &) = delete;
	~Shell();

	bool exec_command();
	void set_args(std::vector<char*>& c_args);
	void set_cwd();
	void print_cwd();
	std::vector<char*> convert_args(std::vector<std::string>& store);

private:
	std::vector<char*> args;// nullptr in final
	std::filesystem::path cur_dir;
};
