#include <cstring>
#include <pwd.h>
#include <sys/wait.h>
#include <unistd.h>

#include <iostream>

#include "shell.hpp"

#include "sys.hpp"

Shell::Shell(){
	set_cwd();
}
Shell::Shell(std::vector<std::string>){}
Shell::~Shell(){
	std::cout << "\n[EXIT]" << std::endl;
}

fs::path Shell::format_prompt_path(){
	if (cur_dir.empty() || home_path.empty()) {
        return cur_dir;
    }

    fs::path norm_cur = cur_dir.lexically_normal();
    fs::path norm_home = home_path.lexically_normal();

    if (norm_cur == norm_home) {
        return "~";
    }

    fs::path rel = norm_cur.lexically_relative(norm_home);
    if (!rel.empty() && rel.begin() != rel.end() && *rel.begin() != "..") {
        fs::path out = "~";
        if (rel != ".") {
            out /= rel;
        }
        return out;
    }

    return cur_dir;
}

bool Shell::exec_command(){
	pid_t pid = fork();
	if (pid == 0) {
		execvp(args.at(0), args.data());	
		perror("execvp");
		_exit(127);
   	    return false;
	}
	if (pid > 0) {
		waitpid(pid, nullptr, 0);
		return true;
	}else{
		perror("fork");
		return false;
	}
}
void Shell::set_args(std::vector<std::string> arguments){
	args_str = std::move(arguments);
	args = convert_args(args_str);
}
std::vector<char*> Shell::convert_args(std::vector<std::string>& store){
	std::vector<char*> cur_args{};
	cur_args.reserve(store.size() + 1);
	for (auto& item : store) {
		cur_args.emplace_back(std::move(item.data()));
	}
	cur_args.emplace_back(nullptr);
	return cur_args;
}
void Shell::set_cwd(){
	std::error_code ec;
	home_path = get_home_path();
	auto cwd = std::filesystem::current_path(ec);
	if (ec) {
		std::cerr << "Error: unkown path" << std::endl;
		cur_dir = "<unkownpath>";
	}else{
		cur_dir = cwd;
	}
}
void Shell::print_cwd(){
	if (!cur_dir.empty()) {
        fs::path display = format_prompt_path();
        std::cout << display.string() << '\n';
    }
	std::cout << "❯" << std::flush;
}
void Shell::print_err(){
	std::string text{};
	std::cerr << "This shell not support this: ";
	for (auto item : args_str) {
		std::cerr << item;
	}
	std::cerr << std::endl;
}
bool Shell::check_clear_state(){
	if (!args.empty() && args[0] != nullptr) {
		if (std::strcmp(args[0],"L") == 0) {
			return true;
		}
	}
	return false;
}

bool Shell::check_cd(){
	for (size_t i = 0; i < args.size(); ++i) {
		if (args[i] == nullptr) {
			break;
		}
		if (std::strcmp(args[0], "cd") == 0) {
			if (std::strcmp(args[1], "~") == 0) {
				chdir("/home");
				set_cwd();
				return true;
			}
			int ret = chdir(args[1]);
			if (ret != 0) {
				std::cerr << args[1] << " is not a valid directory" << std::endl;
			}
			set_cwd();
			return true;
		}
	}
	return false;
}
std::filesystem::path Shell::get_home_path(){
	if (const char* env_home = std::getenv("HOME"); env_home && *env_home != '\0') {
        return std::filesystem::path(env_home);
    }

    if (passwd* pw = getpwuid(getuid()); pw && pw->pw_dir) {
        return std::filesystem::path(pw->pw_dir);
    }
    return {};

}
bool Shell::check_builtin(){
	if (check_cd()) {
		return true;
	}
	if (check_clear_state()) {
		std::cout << "\033[2J\033[H";
		return true;
	}
	return false;
}
void Shell::cool_cmd(){
	std::string content = Sys::read_file("/proc/cpuinfo");
	std::cout << content << std::endl;
	// TODO: make my fastfetch
	// OS /etc/os-release 
	// User can get from home path
	// CPU read /proc/cpuinfo and get model name
	// GPU read /proc/driver/nvidia/gpus/0000:07:00.0/information get Model
	// RAM read /proc/meminfo get MemTotal, MemFree, MemAvaiable
}
