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
	bool check_builtin();
	void cool_cmd(); 
	std::vector<char*> convert_args(std::vector<std::string>& store);

private:
	void set_cwd();
	fs::path cur_dir;
	fs::path home_path;

	bool check_clear_state(); 
	bool check_cd();
	bool check_cool();
	fs::path get_home_path();
	std::string get_user();
	std::vector<char*> args;// nullptr in final
	std::vector<std::string> args_str;
	fs::path format_prompt_path();
};
