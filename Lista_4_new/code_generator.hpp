#ifndef CODE_GENERATOR_HPP
#define CODE_GENERATOR_HPP

#include <memory>
#include <vector>
#include <string>
#include <limits>
#include "memory_allocator.hpp"
#include "semantic_analyser.hpp"
#include "memory_array.hpp"

class CodeRow {
    public:
        long long num;
        std::string proc;
        std::string instruction;
        long long argument;

        CodeRow(long long num, std::string proc, std::string instruction, long long argument);
};

class CodeFinalRow {
    public:
        std::string instruction;
        long long argument;

        CodeFinalRow(std::string instruction, long long argument);
};


class CodeGenerator {
    public:
        long long current_instruction = 0;
        std::vector<CodeRow> code;
        std::vector<CodeFinalRow> code_final;

        CodeGenerator() = default;
        void runCodeGenerator(ProgramNode * root, MemoryArray * memory_array);
        void transformToFinal();
        void printCode();
        void printFinalCode();
    protected:
        long long setIterator();
        void recursiveCodeGenerator(NodeAST * curr, MemoryArray * memory_array, std::string curr_proc);
        std::vector<ArrayRow>::iterator findInArrayRow(std::string name, std::string proc, MemoryArray* memory_array);
        long long get_number_of(std::string name, std::string proc, MemoryArray* memory_array, IdentifierNode* argument);
        long long findFirstWithLabel(std::string label);
};

#endif // CODE_GENERATOR_HPP
