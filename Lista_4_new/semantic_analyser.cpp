#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
#include "memory_allocator.hpp"
#include "ast_tree.hpp"
#include "semantic_analyser.hpp"

void readTypeCheck(const IdentifierNode* argument, Memory* memory) {
    std::vector<VariableRow>::iterator it = memory->findInStacks(*(argument->name));

    if (it != memory->stacks[memory->stacks.size() - 1].end()){
        if(it->isArray == true){
            if(argument->index == nullptr){
                std::cout << "ERROR: No given array index." << std::endl;
            }
            else if(argument->index->type() == "ValueNode"){
                const ValueNode* value = dynamic_cast<const ValueNode*>(argument->index);
                if(value->value >= it->begin && value->value <= it->end){
                    it->hasValue = true;
                }
                else{
                    std::cout << "ERROR: Given index is out of range." << std::endl;
                }
            }
            else{
                const IdentifierNode* variable = dynamic_cast<const IdentifierNode*>(argument->index);
                std::vector<VariableRow>::iterator it_argument = memory->findInStacks(*(variable->name));
                if (it_argument != memory->stacks[memory->stacks.size() - 1].end()){
                    if(it_argument->hasValue == true){
                        it->hasValue = true;
                    }
                    else{
                        std::cout << "ERROR: Variable given as an index has no value." << std::endl;
                    }
                }
                else{
                    std::cout << "ERROR: Unknown variable argument name." << std::endl;
                }
            }
        }
        else{
            if(it->isIterator == true){
                std::cout << "ERROR: Iterator cannot be modified." << std::endl;
            }
            else if(argument->index == nullptr){
                it->hasValue = true;
            }
            else{
                std::cout << "ERROR: Variable is not an array." << std::endl;
            }
        }
    } 
    else{
        std::cout << "ERROR: Unknown variable name." << std::endl;
    }
}

void writeTypeCheck(const IdentifierNode* argument, Memory* memory) {
    std::vector<VariableRow>::iterator it = memory->findInStacks(*(argument->name));
    if(it == memory->stacks[memory->stacks.size() - 1].end()){
        std::cout << "ERROR: Unknown variable name." << std::endl;
    }
    else{
        if(it->isArray == true){
            if(argument->index == nullptr){
                std::cout << "ERROR: No given array index." << std::endl;
            }
            else if(argument->index->type() == "ValueNode"){
                const ValueNode* value = dynamic_cast<const ValueNode*>(argument->index);
                if(value->value < it->begin || value->value > it->end){
                    std::cout << "ERROR: Given index is out of range." << std::endl;
                }
            }
            else{
                const IdentifierNode* variable = dynamic_cast<const IdentifierNode*>(argument->index);
                std::vector<VariableRow>::iterator it_argument = memory->findInStacks(*(variable->name));
                if (it_argument == memory->stacks[memory->stacks.size() - 1].end()){
                    std::cout << "ERROR: Unknown variable argument name." << std::endl;
                }
                else if(it_argument->hasValue == false){
                        std::cout << "ERROR: Variable given as an index has no value." << std::endl;
                }
            }
        }
        else{
            if(argument->index != nullptr){
                std::cout << "ERROR: Variable is not an array." << std::endl;
            }
            else if(it->hasValue == false){
                std::cout << "ERROR: Variable has no value." << std::endl;
            }
        }
    }
}

void callTypeCheck(const IdentifierNode* argument, Memory* memory, size_t index, int i) {
    std::vector<VariableRow>::iterator it = memory->findInStacks(*(argument->name));
    if(it == memory->stacks[memory->stacks.size() - 1].end()){
        std::cout << "ERROR: Unknown argument name." << std::endl;
    }
    else{
        if(it->isArray == true && !memory->calls[index][i].isArray){
            std::cout << "ERROR: An variable is required as an argument." << std::endl;
        }
        else if(it->isArray == false && memory->calls[index][i].isArray){
            std::cout << "ERROR: An array is required as an argument." << std::endl;
        }
    }
}

void SemanticAnalyser::addError(int num) {
    errors.push_back("error: " + std::to_string(num));
}

void SemanticAnalyser::printErrors() {
    for(const auto &msg : errors){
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
        const AssignmentNode* ptr = dynamic_cast<const AssignmentNode*>(curr);
        const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->identifier);
        readTypeCheck(argument, memory);
        if(ptr->expression->type() == "BinaryExpressionNode"){
            recursiveAnalyser(ptr->expression, memory);
        }
        else if(ptr->expression->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->expression);
            writeTypeCheck(argument,memory);
        }
    }
    else if(curr_type == "IfNode"){
        std::cout << "#" << curr_type << std::endl;
        const IfNode* ptr = dynamic_cast<const IfNode*>(curr);
        recursiveAnalyser(ptr->condition, memory);
        recursiveAnalyser(ptr->thenCommands, memory);
        if(ptr->elseCommands != nullptr){
            recursiveAnalyser(ptr->elseCommands, memory);
        }
    }
    else if(curr_type == "WhileNode"){
        std::cout << "#" << curr_type << std::endl;
        const WhileNode* ptr = dynamic_cast<const WhileNode*>(curr);
        recursiveAnalyser(ptr->condition, memory);
        recursiveAnalyser(ptr->commands, memory);
    }
    else if(curr_type == "ForDownNode"){
        std::cout << "#" << curr_type << std::endl;
        const ForDownNode* ptr = dynamic_cast<const ForDownNode*>(curr);
        //Sprawdzenie from i to
        if(ptr->from->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->from);
            writeTypeCheck(argument,memory);
        }
        if(ptr->to->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->to);
            writeTypeCheck(argument,memory);
        }
        //tworzenie iteratora
        std::vector<VariableRow>::iterator it = memory->findInStacks(*(ptr->iterator));
        if(it != memory->stacks[memory->stacks.size() - 1].end()){
            std::cout << "ERROR: Name of iterator is used." << std::endl;
        }
        memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->iterator), false, true, 1, -1, true));
        //wykonanie bloku kodu
        recursiveAnalyser(ptr->commands, memory);
        //usunięcie iteratora po zakończeniu pętli
        memory->stacks[memory->stacks.size() - 1].pop_back();
    }
    else if(curr_type == "ForUpNode"){
        std::cout << "#" << curr_type << std::endl;
        const ForUpNode* ptr = dynamic_cast<const ForUpNode*>(curr);
        //Sprawdzenie from i to
        if(ptr->from->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->from);
            writeTypeCheck(argument,memory);
        }
        if(ptr->to->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->to);
            writeTypeCheck(argument,memory);
        }
        //tworzenie iteratora
        std::vector<VariableRow>::iterator it = memory->findInStacks(*(ptr->iterator));
        if(it != memory->stacks[memory->stacks.size() - 1].end()){
            std::cout << "ERROR: Name of iterator is used." << std::endl;
        }
        memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->iterator), false, true, 1, -1, true));
        //wykonanie bloku kodu
        recursiveAnalyser(ptr->commands, memory);
        //usunięcie iteratora po zakończeniu pętli
        memory->stacks[memory->stacks.size() - 1].pop_back();
    }
    else if(curr_type == "RepeatUntilNode"){
        std::cout << "#" << curr_type << std::endl;
        const RepeatUntilNode* ptr = dynamic_cast<const RepeatUntilNode*>(curr);
        recursiveAnalyser(ptr->commands, memory);
        recursiveAnalyser(ptr->condition, memory);
    }
    else if(curr_type == "ProcedureCallNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProcedureCallNode* ptr = dynamic_cast<const ProcedureCallNode*>(curr);
        std::vector<std::string>::iterator it = memory->findInNames(*(ptr->procedureName));
        if(it == memory->names.end()){
            std::cout << "ERROR: Unknown procedure name." << std::endl;
        }
        else if(it == memory->names.end() - 1){
            std::cout << "ERROR: Recursive call is not allowed." << std::endl;
        }
        size_t index = std::distance(memory->names.begin(), it);
        if(memory->calls[index].size() != ptr->arguments->args.size()){
            std::cout << "ERROR: Wrong number of parameters." << std::endl;
        }
        for(int i = 0; i < ptr->arguments->args.size(); i++){
            const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(ptr->arguments->args[i]);
            callTypeCheck(tmp, memory, index, i);
        }
    }
    else if(curr_type == "ProcedureCallArguments"){
        std::cout << "#" << curr_type << std::endl;
        //not used
    }
    else if(curr_type == "WriteNode"){
        std::cout << "#" << curr_type << std::endl;
        const WriteNode* ptr = dynamic_cast<const WriteNode*>(curr);
        if(ptr->expression->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->expression);
            writeTypeCheck(argument,memory);
        }
    }
    else if(curr_type == "ReadNode"){
        std::cout << "#" << curr_type << std::endl;
        const ReadNode* ptr = dynamic_cast<const ReadNode*>(curr);
        const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->identifier);
        readTypeCheck(argument, memory);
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
        const ConditionNode* ptr = dynamic_cast<const ConditionNode*>(curr);
        if(ptr->leftOperand->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->leftOperand);
            writeTypeCheck(argument,memory);
        }
        if(ptr->rightOperand->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->rightOperand);
            writeTypeCheck(argument,memory);
        }
    }
    else if(curr_type == "BinaryExpressionNode"){
        std::cout << "#" << curr_type << std::endl;
        const BinaryExpressionNode* ptr = dynamic_cast<const BinaryExpressionNode*>(curr);
        if(ptr->leftOperand->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->leftOperand);
            writeTypeCheck(argument,memory);
        }
        if(ptr->rightOperand->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->rightOperand);
            writeTypeCheck(argument,memory);
        }
    }
    else if(curr_type == "IdentifierNode"){
        std::cout << "#" << curr_type << std::endl;
        //not used
    }
    else if(curr_type == "ValueNode"){
        std::cout << "#" << curr_type << std::endl;
        //not used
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
