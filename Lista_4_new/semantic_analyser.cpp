#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
#include "memory_allocator.hpp"
#include "ast_tree.hpp"
#include "semantic_analyser.hpp"

void SemanticAnalyser::addError(int num) {
    errors.push_back("error: " + std::to_string(num));
}

void SemanticAnalyser::printErrors() {
    for(const auto msg : errors){
        std::cout << msg << std::endl;
    }
}

void SemanticAnalyser::recursiveAnalyser(NodeAST * curr, Memory * memory) {
    std::string curr_type = curr->type();
    if(curr_type == "ProgramNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProgramNode* ptr = dynamic_cast<const ProgramNode*>(curr);
        if(ptr->procedures != nullptr){
            recursiveAnalyser(ptr->procedures, memory);
        }
        if(ptr->mainBlock != nullptr){
            recursiveAnalyser(ptr->mainBlock, memory);
        }
        else{
            std::cout << "ERROR: No main procedure." << std::endl;
            
        }
    }
    else if(curr_type == "ProceduresNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProceduresNode* ptr = dynamic_cast<const ProceduresNode*>(curr);
        if(!ptr->procedures.empty()){
            for (ProcedureNode* procedure : ptr->procedures) {
                recursiveAnalyser(procedure, memory);
            }
        }
    }
    else if(curr_type == "ProcedureNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProcedureNode* ptr = dynamic_cast<const ProcedureNode*>(curr);
        memory->stacks.emplace_back();
        memory->calls.emplace_back();
        recursiveAnalyser(ptr->arguments, memory);
        recursiveAnalyser(ptr->declarations, memory);
        recursiveAnalyser(ptr->commands, memory);
    }
    else if(curr_type == "ProcedureHeadNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProcedureHeadNode* ptr = dynamic_cast<const ProcedureHeadNode*>(curr);
        memory->names.push_back(*(ptr->name));
        recursiveAnalyser(ptr->arguments, memory);
    }
    else if(curr_type == "ArgumentsNode"){
        std::cout << "#" << curr_type << std::endl;
        const ArgumentsNode* ptr = dynamic_cast<const ArgumentsNode*>(curr);
        if(!ptr->arguments.empty()){
            for (ArgumentNode* argument : ptr->arguments) {
                recursiveAnalyser(argument, memory);
            }
        } 
    }
    else if(curr_type == "ArgumentNode"){
        std::cout << "#" << curr_type << std::endl;
        const ArgumentNode* ptr = dynamic_cast<const ArgumentNode*>(curr);
        memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->argumentName), ptr->isArray, false, 1, -1, true));
        memory->calls[memory->stacks.size() - 1].push_back(ProcCallRow(*(ptr->argumentName), ptr->isArray));
    }
    else if(curr_type == "MainNode"){
        std::cout << "#" << curr_type << std::endl;
        const MainNode* ptr = dynamic_cast<const MainNode*>(curr);
        memory->names.push_back("main");
        memory->stacks.emplace_back();
        memory->calls.emplace_back();
        recursiveAnalyser(ptr->decl, memory);
        recursiveAnalyser(ptr->body, memory);
    }
    else if(curr_type == "DeclarationsNode"){
        std::cout << "#" << curr_type << std::endl;
        const DeclarationsNode* ptr = dynamic_cast<const DeclarationsNode*>(curr);
        if(!ptr->declarations.empty()){
            for (DeclarationNode* variable : ptr->declarations) {
                recursiveAnalyser(variable, memory);
            }
        }
    }
    else if(curr_type == "AssignmentNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "IfNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "WhileNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "ForDownNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "ForUpNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "RepeatUntilNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "ProcedureCallNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "ProcedureCallArguments"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "WriteNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "ReadNode"){
        //DODAĆ OBSŁUGĘ TABLIC
        std::cout << "#" << curr_type << std::endl;
        const ReadNode* ptr = dynamic_cast<const ReadNode*>(curr);
        std::string name = *(ptr->identifier->name);
        std::cout << "##" << name << std::endl;
        auto it = std::find_if(memory->stacks[memory->stacks.size() - 1].begin(), memory->stacks[memory->stacks.size() - 1].end(), [&name](const VariableRow& row) {
            return row.name == name;
        });

        if (it != memory->stacks[memory->stacks.size() - 1].end()) {
            if(it->isArray == true && ptr->identifier->index == nullptr) {
                std::cout << "ERROR: Variable is an array." << std::endl;
            }
            else{
                int index = std::distance(memory->stacks[memory->stacks.size() - 1].begin(), it);
                memory->stacks[memory->stacks.size() - 1][index].hasValue = true;
            }
        } else {
            std::cout << "ERROR: Unknown variable." << std::endl;
        }
    }
    else if(curr_type == "CommandsNode"){
        std::cout << "#" << curr_type << std::endl;
        const CommandsNode* ptr = dynamic_cast<const CommandsNode*>(curr);
        if(!ptr->body.empty()){
            for(int i = 0; i < ptr->body.size(); i++){
                recursiveAnalyser(ptr->body[i], memory);
            }
        }
    }
    else if(curr_type == "DeclarationNode"){
        std::cout << "#" << curr_type << std::endl;
        const DeclarationNode* ptr = dynamic_cast<const DeclarationNode*>(curr);
        if(ptr->arraySize == -1){
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->identifier->name), false, false, ptr->arrayBegin, ptr->arrayEnd, false));
        }
        else{
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->identifier->name), true, false, ptr->arrayBegin, ptr->arrayEnd, false));
        }
    }
    else if(curr_type == "ConditionNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "BinaryExpressionNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "IdentifierNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else if(curr_type == "ValueNode"){
        std::cout << "#" << curr_type << std::endl;
    }
    else{
        std::cout << "ERROR: Unknown node type." << std::endl;
    }
}

bool SemanticAnalyser::runSemanticAnalyser(ProgramNode * root, Memory * memory) {
    recursiveAnalyser(root, memory);
    if(errors.empty()) { return true; }
    else { printErrors(); return false; }
}
