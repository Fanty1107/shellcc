#include <sys/wait.h>
#include <unistd.h>

#include <vector>

#include "shell.hpp"
#include "utils.hpp"

int main(void){
	Shell sh{};
	std::vector<std::string> args{};
	sh.print_cwd();
	while (std::optional<std::string> line = Utils::read_line()) {
		if (!line.has_value()) {
			continue;
		}
		sh.print_cwd();
		args = Utils::tokenizer(line.value());
		sh.set_args(args);
		if (!sh.exec_command()) {
			sh.print_err();
			return 1;
		}
	} 
	return 0;
}
