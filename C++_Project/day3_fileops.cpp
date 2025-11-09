#include <iostream>
#include <filesystem>
#include <fstream>   
namespace fs = std::filesystem;

int main() {
    std::string cmd;
    std::cout << "Commands: create <file> | delete <file> | copy <src> <dst> | move <src> <dst> | quit\n";

    while (true) {
        std::cout << "> ";
        std::getline(std::cin, cmd);

        if (cmd == "quit") break;

        if (cmd.rfind("create ", 0) == 0) {
            std::string name = cmd.substr(7);
            std::ofstream(name);  
            std::cout << "File created: " << name << "\n";
        }
        else if (cmd.rfind("delete ", 0) == 0) {
            std::string name = cmd.substr(7);
            if (fs::exists(name)) {
                fs::remove(name);
                std::cout << "File deleted: " << name << "\n";
            } else std::cout << "File not found!\n";
        }
        else if (cmd.rfind("copy ", 0) == 0) {
            std::string src, dst;
            std::istringstream(cmd.substr(5)) >> src >> dst;
            fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
            std::cout << "Copied: " << src << " → " << dst << "\n";
        }
        else if (cmd.rfind("move ", 0) == 0) {
            std::string src, dst;
            std::istringstream(cmd.substr(5)) >> src >> dst;
            fs::rename(src, dst);
            std::cout << "Moved: " << src << " → " << dst << "\n";
        }
        else std::cout << "Invalid command!\n";
    }

    return 0;
}
