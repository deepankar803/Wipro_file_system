#include <iostream>
#include <filesystem>
#include <string>
namespace fs = std::filesystem;

int main() {
    fs::path current = fs::current_path();   
    std::string command;

    std::cout << "Commands: ls | cd <dir> | pwd | quit\n";

    while (true) {
        std::cout << "\n" << current << " > ";
        std::getline(std::cin, command);

        if (command == "quit") break;
        else if (command == "ls") {
            for (auto& e : fs::directory_iterator(current))
                std::cout << e.path().filename().string() << "\n";
        }
        else if (command.rfind("cd ", 0) == 0) {
            std::string dir = command.substr(3);
            fs::path newPath = current / dir;

            if (fs::exists(newPath) && fs::is_directory(newPath))
                current = fs::canonical(newPath);  
            else
                std::cout << "Directory not found!\n";
        }
        else if (command == "pwd")
            std::cout << "Current path: " << current << "\n";
        else
            std::cout << "Unknown command!\n";
    }

    std::cout << "Exiting program.\n";
    return 0;
}
