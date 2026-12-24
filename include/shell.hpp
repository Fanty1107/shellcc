#pragma once

#include <filesystem>
#include <vector>

namespace fs = std::filesystem;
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
	bool check_clear_state(); 
	bool check_cd();
	void cool_cmd(); // TODO: make a bultin cool cmd for something
	std::vector<char*> convert_args(std::vector<std::string>& store);
	fs::path get_home_path();

private:
	void set_cwd();
	fs::path cur_dir;
	fs::path home_path;

	std::vector<char*> args;// nullptr in final
	std::vector<std::string> args_str;
	fs::path format_prompt_path();
};
