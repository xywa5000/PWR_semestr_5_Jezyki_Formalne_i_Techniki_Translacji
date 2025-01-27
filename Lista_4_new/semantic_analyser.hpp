#ifndef SEMANTIC_ANALYSER_HPP
#define SEMANTIC_ANALYSER_HPP

#include <memory>
#include <vector>
#include <string>
#include "memory_allocator.hpp"
#include "ast_tree.hpp"

bool semanticAnalyser(NodeAST * curr, Memory * memory);

bool runSemanticAnalyser(ProgramNode * root, Memory * memory);

#endif // SEMANTIC_ANALYSER_HPP
