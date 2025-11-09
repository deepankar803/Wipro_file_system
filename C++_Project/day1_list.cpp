#include <iostream>        
#include <filesystem>      
namespace fs = std::filesystem;  

int main() {
    std::string path = ".";  
    std::cout << "Files in directory: " << fs::absolute(path) << "\n\n";

    try {
        
        for (const auto& entry : fs::directory_iterator(path)) {
            if (entry.is_directory())
                std::cout << "[DIR]  ";
            else
                std::cout << "[FILE] ";
            std::cout << entry.path().filename().string() << "\n";
        }
    } catch (const fs::filesystem_error& e) {
        
        std::cerr << "Error: " << e.what() << "\n";
    }

    return 0;
}
