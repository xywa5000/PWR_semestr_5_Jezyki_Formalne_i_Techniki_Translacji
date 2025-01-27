#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include "memory_allocator.hpp"
#include "ast_tree.hpp"

bool semanticAnalyser(NodeAST * curr, Memory * memory) {
    std::string curr_type = curr->type();
    if(curr_type == "ProgramNode"){
        std::cout << curr_type << std::endl;
        const ProgramNode* ptr = dynamic_cast<const ProgramNode*>(curr);
        if(ptr->procedures != nullptr){
            semanticAnalyser(ptr->procedures, memory);
        }
        if(ptr->mainBlock != nullptr){
            semanticAnalyser(ptr->mainBlock, memory);
        }
        else{
            std::cout << "ERROR: No main procedure." << std::endl;
            return false;
        }
        return true;
    }
    else if(curr_type == "ProceduresNode"){
        std::cout << curr_type << std::endl;
        const ProceduresNode* ptr = dynamic_cast<const ProceduresNode*>(curr);
        if(!ptr->procedures.empty()){
            for (ProcedureNode* procedure : ptr->procedures) {
                semanticAnalyser(procedure, memory);
            }
        }
        return true;
    }
    else if(curr_type == "ProcedureNode"){
        std::cout << curr_type << std::endl;
        const ProcedureNode* ptr = dynamic_cast<const ProcedureNode*>(curr);
        memory->stacks.emplace_back();
        memory->calls.emplace_back();
        semanticAnalyser(ptr->arguments, memory);
        semanticAnalyser(ptr->commands, memory);
        semanticAnalyser(ptr->declarations, memory);
        return true;
    }
    else if(curr_type == "ProcedureHeadNode"){
        std::cout << curr_type << std::endl;
        const ProcedureHeadNode* ptr = dynamic_cast<const ProcedureHeadNode*>(curr);
        memory->names.push_back(*(ptr->name));
        semanticAnalyser(ptr->arguments, memory);
        return true;
    }
    else if(curr_type == "ArgumentsNode"){
        std::cout << curr_type << std::endl;
        const ArgumentsNode* ptr = dynamic_cast<const ArgumentsNode*>(curr);
        if(!ptr->arguments.empty()){
            for (ArgumentNode* argument : ptr->arguments) {
                semanticAnalyser(argument, memory);
            }
        }
        return true;
    }
    else if(curr_type == "ArgumentNode"){
        std::cout << curr_type << std::endl;
        const ArgumentNode* ptr = dynamic_cast<const ArgumentNode*>(curr);
        memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->argumentName), ptr->isArray, false, 0, 0, true));
        memory->calls[memory->stacks.size() - 1].push_back(ProcCallRow(*(ptr->argumentName), ptr->isArray));
        return true;
    }
    else if(curr_type == "MainNode"){
        std::cout << curr_type << std::endl;
        return true;
    }
    else if(curr_type == "DeclarationsNode"){
        return true;
    }
    else if(curr_type == "AssignmentNode"){
        return true;
    }
    else if(curr_type == "IfNode"){
        return true;
    }
    else if(curr_type == "WhileNode"){
        return true;
    }
    else if(curr_type == "ForDownNode"){
        return true;
    }
    else if(curr_type == "ForUpNode"){
        return true;
    }
    else if(curr_type == "RepeatUntilNode"){
        return true;
    }
    else if(curr_type == "ProcedureCallNode"){
        return true;
    }
    else if(curr_type == "ProcedureCallArguments"){
        return true;
    }
    else if(curr_type == "WriteNode"){
        return true;
    }
    else if(curr_type == "ReadNode"){
        return true;
    }
    else if(curr_type == "CommandsNode"){
        return true;
    }
    else if(curr_type == "DeclarationNode"){
        return true;
    }
    else if(curr_type == "ConditionNode"){
        return true;
    }
    else if(curr_type == "BinaryExpressionNode"){
        return true;
    }
    else if(curr_type == "IdentifierNode"){
        return true;
    }
    else if(curr_type == "ValueNode"){
        return true;
    }
    else{
        std::cout << "ERROR: Unknown node type." << std::endl;
        return false;
    }
}

void runSemanticAnalyser(ProgramNode * root, Memory * memory) {
    semanticAnalyser(root, memory);
}
