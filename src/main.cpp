#include <sys/wait.h>
#include <unistd.h>

#include <iostream>
#include <vector>

#include "shell.hpp"
#include "utils.hpp"

int main(void){
	Shell sh{};
	std::vector<std::string> args{};
	while (std::optional<std::string> line = Utils::read_line([&sh]() { sh.print_cwd(); })){
		args = Utils::tokenizer(line.value());
		sh.set_args(args);
		if(sh.check_cd()){
			continue;
		}
		if(sh.check_clear_state()){
			std::cout << "\033[2J\033[H";
			continue;
		}
		if (!sh.exec_command()) {
			sh.print_err();
			return 1;
		}
	} 
	return 0;
}
