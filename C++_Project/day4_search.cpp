#include <iostream>
#include <filesystem>
namespace fs = std::filesystem;

int main() {
    std::string keyword;
    std::cout << "Enter a keyword to search: ";
    std::getline(std::cin, keyword);

    std::cout << "\nSearching for '" << keyword << "'...\n\n";

    try {
        for (auto& e : fs::recursive_directory_iterator(".")) {
            std::string name = e.path().filename().string();
            if (name.find(keyword) != std::string::npos)
                std::cout << e.path().string() << "\n";
        }
    } catch (...) {
        std::cout << "Error while searching!\n";
    }

    return 0;
}
