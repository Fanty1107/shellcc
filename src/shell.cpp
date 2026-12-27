#include <cstring>
#include <pwd.h>
#include <sys/wait.h>
#include <unistd.h>

#include <iostream>

#include "shell.hpp"

#include "sys.hpp"
#include "utils.hpp"

Shell::Shell(){
	set_cwd();
}
Shell::Shell(std::vector<std::string>){}
Shell::~Shell(){
	std::cout << "\n[EXIT]" << std::endl;
	args_str.clear();
	args.clear();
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
		std::cerr << "fy: Unknow command: " << args.at(0) << '\n' << std::endl;
		_exit(127);
   	    return false;
	}
	if (pid > 0) {
		waitpid(pid, nullptr, 0);
		std::cout << '\n';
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
bool Shell::check_clear_state(){
	if (!args.empty() && args[0] != nullptr) {
		if (std::strcmp(args[0],"L") == 0) {
			return true;
		}
	}
	return false;
}
bool Shell::check_cool(){
	if (!args.empty() && args[0] != nullptr) {
		if (std::strcmp(args[0], "cool") == 0) {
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
std::string Shell::get_user(){
	std::string user{};
	std::string home = get_home_path().string();
	size_t idx = 6;//  /home/ skiped
	for(;idx < home.size(); ++idx){
		user.push_back(home[idx]);	
	}
	return user;
}
bool Shell::check_builtin(){
	if (check_cd()) {
		return true;
	}
	if (check_clear_state()) {
		std::cout << "\033[2J\033[H";
		return true;
	}
	if (check_cool()) {
		cool_cmd();
		return true;
	}
	return false;
}
void Shell::cool_cmd(){
	std::cout << "\033[2J\033[H" << std::endl;
	const std::string os_content = Sys::read_file(Sys::os_info);
	const std::string cpu_content = Sys::read_file(Sys::cpu_path);
	const std::string gpu_content = Sys::read_file(Sys::gpu_path);
	const std::string ram_content = Sys::read_file(Sys::ram_path);

	std::cout << "User -> " << get_user() << std::endl;
	std::cout << "OS -> " << Sys::get_os_name(os_content) << std::endl;
	std::cout << "Cpu -> " << Sys::get_cpu_name(cpu_content) << std::endl;
	std::cout << "GPU -> "<<Sys::get_gpu_name(gpu_content) << std::endl;
	Sys::Ram m_ram = Sys::get_ram(ram_content);
	std::cout << "Ram -> " << 
		Utils::kb_to_GiB(m_ram.total - m_ram.available) <<  " GiB " <<
		" / " << Utils::kb_to_GiB(m_ram.total) << " GiB\n" << std::endl;
}
