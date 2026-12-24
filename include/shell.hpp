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
	void set_args(std::vector<std::string> arguments);
	void print_cwd();
	void print_err();
	void clear_state(); //TODO: clear all the screen like CTRL + L
	void check_cd();
	std::vector<char*> convert_args(std::vector<std::string>& store);

private:
	void set_cwd();
	std::vector<char*> args;// nullptr in final
	std::vector<std::string> args_str;
	std::filesystem::path cur_dir;
};
