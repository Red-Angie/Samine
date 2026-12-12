
#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <sstream>
#include <stdexcept>
#include "../includes/Errors.hpp"
std::string GetFileData(const std::string& filename) {
    if (!std::filesystem::exists(filename)){
        throw Samine::Error(("File Doesn't Exist/Or I can't find it!: " + filename));
    }
    std::ifstream file(filename);
    if (!file.is_open()){
        throw Samine::Error(("Can't Open File!", filename));
    }
    std::string line;
    std::string sourcecode;
    while (std::getline(file, line)){
      sourcecode += line + '\n'; // Use += to append
    }
 
    return sourcecode;
}

int main(int argc, const char* argv[]) {
    if (argc <= 1) {
        std::cout << "use: SaC filename.sc\n";
        return 1;
    }
    std::string src = GetFileData(argv[1]);
}
