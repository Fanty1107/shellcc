#include <sys/wait.h>
#include <unistd.h>

#include <iostream>

#include "shell.hpp"


Shell::Shell(){
	set_cwd();
}
Shell::Shell(std::vector<std::string> arg_str){}
Shell::~Shell(){}

bool Shell::exec_command(){
	pid_t pid = fork();
	if (pid == 0) {
		execvp(args.at(0), args.data());	
		perror("execvp");
		return false;
	}
	if (pid > 0) {
		waitpid(pid, nullptr, 0);
		std::cout << "Exit C++\n";
		return true;
	}else{
		perror("fork");
		return false;
	}
}
void Shell::set_args(std::vector<char*>& c_args){
	args = std::move(c_args);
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
		std::cout << "Error: unkown path" << std::endl;
		cur_dir = "<unkownpath>";
	}else{
		cur_dir = cwd;
	}
}
void Shell::print_cwd(){
	std::cout << cur_dir.string() << std::endl;
	std::cout << "❯" << std::flush;
}
