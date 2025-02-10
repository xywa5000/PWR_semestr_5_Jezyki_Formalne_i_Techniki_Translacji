#ifndef INOUT_HPP
#define INOUT_HPP

#include <fstream>
#include <string>
#include "code_generator.hpp"

class InOut {
    public:
        InOut(int argc, char** argv);
        FILE * readCode();
        bool writeCode(std::vector<CodeFinalRow>& final_code);
        bool print_details = false;
    protected:
        std::string in_file;
        std::string out_file;
};

#endif // INOUT_HPP