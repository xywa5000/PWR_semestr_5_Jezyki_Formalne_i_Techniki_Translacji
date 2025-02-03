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
        std::string proc;
        long long argument;


        CodeIntermediateRow(long long num, std::string ET_in, std::string instruction, std::string ET_out, long long argument, std::string proc);
};

class CodeFinalRow {
    public:
        std::string instruction;
        long long argument;

        CodeFinalRow(std::string instruction, long long argument);
};


class CodeGenerator {
    public:
        std::string label = "A";
        std::vector<CodeIntermediateRow> code_intermediate;
        std::vector<CodeFinalRow> code_final;

        CodeGenerator() = default;
        void runIntermediateCodeGenerator(ProgramNode * root, MemoryArray * memory_array);
        void runFinalCodeGenerator();
        void transformIntermediateToFinal();
        void printIntermediateCode();
        void printFinalCode();
        std::string nextLabel(std::string label);
    protected:
        void recursiveIntermediateCodeGenerator(NodeAST * curr, MemoryArray * memory_array, std::string curr_proc);
        std::vector<ArrayRow>::iterator findInArrayRow(std::string name, std::string proc, MemoryArray* memory_array);
        long long get_number_of(std::string name, std::string proc, MemoryArray* memory_array, IdentifierNode* argument);
        long long findFirstWithLabel(std::string label);
};

#endif // CODE_GENERATOR_HPP
