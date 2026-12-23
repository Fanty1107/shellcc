#include <sys/wait.h>
#include <unistd.h>

#include <iostream>
#include <vector>

#include "shell.hpp"
#include "utils.hpp"

int main(void){
	Shell sh{};
	std::vector<std::string> args = {"ls", "-la"};
	std::vector<char*> c_args = sh.convert_args(args);
	sh.set_args(c_args);
	
	sh.print_cwd();
	while (auto line = Utils::read_line()) {
		sh.print_cwd();
		//tokenizer line and send in args to convert_args and exec_command	
	}
	if (!sh.exec_command()) {
		std::cerr << "Error in exec_command" << std::endl;
		return 1;
	}
	return 0;
}
