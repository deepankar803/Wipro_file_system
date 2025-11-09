#include <iostream>
#include <filesystem>
#include <sys/stat.h>   
namespace fs = std::filesystem;

int main() {
    std::string cmd;
    std::cout << "Commands: show <file> | chmod <octal> <file> | quit\n";

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, cmd);

        if (cmd == "quit") break;

        if (cmd.rfind("show ", 0) == 0) {
            std::string name = cmd.substr(5);
            if (fs::exists(name)) {
                auto perm = fs::status(name).permissions();
                std::cout << "Permissions: " << (fs::is_regular_file(name) ? "File" : "Dir") << " exists.\n";
            } else std::cout << "File not found.\n";
        }
        else if (cmd.rfind("chmod ", 0) == 0) {
            std::string octal, file;
            std::istringstream(cmd.substr(6)) >> octal >> file;
            mode_t mode = std::stoi(octal, nullptr, 8);  
            if (chmod(file.c_str(), mode) == 0)
                std::cout << "Permissions changed for " << file << "\n";
            else
                std::perror("chmod");
        }
        else std::cout << "Unknown command.\n";
    }

    return 0;
}
