#ifndef SEMANTIC_ANALYSER_HPP
#define SEMANTIC_ANALYSER_HPP

#include <memory>
#include <vector>
#include <string>
#include "memory_allocator.hpp"
#include "ast_tree.hpp"

class SemanticAnalyser {
    public:
        std::vector<std::string> errors;
        SemanticAnalyser() = default;
        bool runSemanticAnalyser(ProgramNode * root, Memory * memory);
    protected:
        void recursiveAnalyser(NodeAST * curr, Memory * memory);
        void controlInOut(std::vector<VariableRow>::iterator it, Memory* memory, bool isIn);
        void addError(std::string error);
        void printErrors();
        void readTypeCheck(const IdentifierNode* argument, Memory* memory);
        void writeTypeCheck(const IdentifierNode* argument, Memory* memory);
        void callTypeCheck(const IdentifierNode* argument, Memory* memory, size_t index, int i);
};

#endif // SEMANTIC_ANALYSER_HPP
