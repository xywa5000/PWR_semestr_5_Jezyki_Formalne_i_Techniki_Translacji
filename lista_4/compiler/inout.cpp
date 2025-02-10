#include "inout.hpp"
#include "code_generator.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

InOut::InOut(int argc, char** argv) {
    if(argc < 3) {
        std::cerr << "\x1b[31mERROR:\x1b[0m Invalid arguments." << std::endl;
        std::cerr << "Usage: compiler <input file> <output file>" << std::endl;
        exit(1);
    }
    this->in_file = argv[1];
    this->out_file = argv[2];
    if(argc == 4 && std::string(argv[3]) == "--details"){
        this->print_details = true;
    }
}

FILE* InOut::readCode() {
    FILE *input_file = fopen(in_file.c_str(), "r");
    if (!input_file) {
        std::cerr << "\x1b[31mERROR:\x1b[0m Cannot open the file with the code for compilation." << std::endl;
        exit(1);
    }
    return input_file;
}

bool InOut::writeCode(std::vector<CodeFinalRow>& final_code) {
    std::cout << "\x1b[34mSaving to file...\x1b[0m" << std::endl;
    std::ofstream output_file(out_file);
    if (!output_file) {
        std::cerr << "\x1b[31mERROR:\x1b[0m Cannot open the file for writing the compiled code." << std::endl;
        return false;
    }
    
    for (const auto& row : final_code) {
        output_file << row.instruction << " ";
        if(row.instruction != "HALF" && row.instruction != "HALT"){
            output_file << row.argument;
        }
        output_file << "\n";
    }
    
    output_file.close();
    std::cout << "\x1b[32mSaving completed.\x1b[0m" << std::endl << std::endl;
    return true;
}