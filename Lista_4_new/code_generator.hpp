#ifndef CODE_GENERATOR_HPP
#define CODE_GENERATOR_HPP

#include <memory>
#include <vector>
#include <string>
#include <limits>
#include "memory_allocator.hpp"
#include "semantic_analyser.hpp"
#include "memory_array.hpp"

class CodeIntermediateRow {
    public:
        long long num;
        std::string ET_in;
        std::string instruction;
        std::string ET_out;
        long long argument;

        CodeIntermediateRow() = default;
};

class CodeFinalRow {
    public:
        std::string instruction;
        long long argument;

        CodeFinalRow() = default;
};


class CodeGenerator {
    public:
        std::vector<CodeIntermediateRow> code_intermediate;
        std::vector<CodeFinalRow> code_final;

        CodeGenerator() = default;
        void runIntermediateCodeGenerator();
        void runFinalCodeGenerator();
        void printIntermediateCode();
        void printFinalCode();
};

#endif // CODE_GENERATOR_HPP
