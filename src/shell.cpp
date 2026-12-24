#include <cstring>
#include <sys/wait.h>
#include <unistd.h>

#include <iostream>

#include "shell.hpp"


Shell::Shell(){
	set_cwd();
}
Shell::Shell(std::vector<std::string>){}
Shell::~Shell(){}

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
	auto cwd = std::filesystem::current_path(ec);
	if (ec) {
		std::cerr << "Error: unkown path" << std::endl;
		cur_dir = "<unkownpath>";
	}else{
		cur_dir = cwd;
	}
}
void Shell::print_cwd(){
	//TODO: make the cwd start in home relative if not in home anymore print absolute
	std::cout << cur_dir.string() << std::endl;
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

void Shell::check_cd(){
	for (size_t i = 0; i < args.size(); ++i) {
		if (args[i] == nullptr) {
			break;
		}
		if (std::strcmp(args[0], "cd") == 0) {
			std::cout << "CD FOI DIGITADO" << std::endl;
		}
	}
}
