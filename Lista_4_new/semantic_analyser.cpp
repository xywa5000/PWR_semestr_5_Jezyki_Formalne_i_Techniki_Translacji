#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include "memory_allocator.hpp"
#include "ast_tree.hpp"
#include "semantic_analyser.hpp"

void controlInOut(std::vector<VariableRow>::iterator it, Memory* memory, bool isIn) {
    if(it->firstIn == false && it->firstOut == false){
        if(isIn) it->firstIn = true;
        else it->firstOut = true;
    }
}

void readTypeCheck(const IdentifierNode* argument, Memory* memory) {
    std::vector<VariableRow>::iterator it = memory->findInStacks(*(argument->name));

    if (it != memory->stacks[memory->stacks.size() - 1].end()){
        if(it->isArray == true){
            if(argument->index == nullptr){
                std::cout << "\x1b[31mERROR:\x1b[0m No given array index." << std::endl;
            }
            else if(argument->index->type() == "ValueNode"){
                const ValueNode* value = dynamic_cast<const ValueNode*>(argument->index);
                if(value->value >= it->begin && value->value <= it->end){
                    it->hasValue = true;
                }
                else{
                    std::cout << "\x1b[31mERROR:\x1b[0m Given index is out of range." << std::endl;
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
                        std::cout << "\x1b[31mERROR:\x1b[0m Variable given as an index has no value." << std::endl;
                    }
                }
                else{
                    std::cout << "\x1b[31mERROR:\x1b[0m Unknown variable argument name." << std::endl;
                }
            }
        }
        else{
            if(it->isIterator == true){
                std::cout << "\x1b[31mERROR:\x1b[0m Iterator cannot be modified." << std::endl;
            }
            else if(argument->index == nullptr){
                it->hasValue = true;
            }
            else{
                std::cout << "\x1b[31mERROR:\x1b[0m Variable is not an array." << std::endl;
            }
        }
        controlInOut(it, memory, true);
    } 
    else{
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown variable name." << std::endl;
    }
}

void writeTypeCheck(const IdentifierNode* argument, Memory* memory) {
    std::vector<VariableRow>::iterator it = memory->findInStacks(*(argument->name));
    if(it == memory->stacks[memory->stacks.size() - 1].end()){
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown variable name." << std::endl;
    }
    else{
        if(it->isArray == true){
            if(argument->index == nullptr){
                std::cout << "\x1b[31mERROR:\x1b[0m No given array index." << std::endl;
            }
            else if(argument->index->type() == "ValueNode"){
                const ValueNode* value = dynamic_cast<const ValueNode*>(argument->index);
                if(value->value < it->begin || value->value > it->end){
                    std::cout << "\x1b[31mERROR:\x1b[0m Given index is out of range." << std::endl;
                }
            }
            else{
                const IdentifierNode* variable = dynamic_cast<const IdentifierNode*>(argument->index);
                std::vector<VariableRow>::iterator it_argument = memory->findInStacks(*(variable->name));
                if (it_argument == memory->stacks[memory->stacks.size() - 1].end()){
                    std::cout << "\x1b[31mERROR:\x1b[0m Unknown variable argument name." << std::endl;
                }
                else if(it_argument->hasValue == false){
                        std::cout << "\x1b[31mERROR:\x1b[0m Variable given as an index has no value." << std::endl;
                }
            }
        }
        else{
            if(argument->index != nullptr){
                std::cout << "\x1b[31mERROR:\x1b[0m Variable is not an array." << std::endl;
            }
            else if(it->hasValue == false){
                std::cout << "\x1b[31mERROR:\x1b[0m Variable has no value." << std::endl;
            }
        }
        controlInOut(it, memory, false);
    }
}

void callTypeCheck(const IdentifierNode* argument, Memory* memory, size_t index, int i) {
    std::vector<VariableRow>::iterator it_in_call = memory->findInStacks(*(argument->name));
    //Sprawdzenie czy zmienna istnieje
    if(it_in_call == memory->stacks[memory->stacks.size() - 1].end()){
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown argument name." << std::endl;
    }
    else{
        //Sprawdzenie zgodności typów
        if(it_in_call->isArray == true && !memory->calls[index][i].isArray){
            std::cout << "\x1b[31mERROR:\x1b[0m An variable is required as an argument." << std::endl;
        }
        else if(it_in_call->isArray == false && memory->calls[index][i].isArray){
            std::cout << "\x1b[31mERROR:\x1b[0m An array is required as an argument." << std::endl;
        }
        //Sprawdzenie zgodności inicjalizacji zmiennych
        std::string tmp = memory->calls[index][i].varName;
        std::vector<VariableRow>::iterator it_in_proc = std::find_if(memory->stacks[index].begin(), memory->stacks[index].end(), [&tmp](const VariableRow& row) {
                return row.name == tmp;
        });
        if(it_in_proc->firstOut == true && it_in_call->hasValue == false && !it_in_call->isArray){
            std::cout << "\x1b[31mERROR:\x1b[0m This argument must have value." << std::endl;
        }
        //Sprawdzenie inicjalizacji w procedurze
        if(it_in_call->hasValue == false && it_in_proc->hasValue == true && !it_in_call->isArray){
            it_in_call->hasValue = true;
            controlInOut(it_in_call, memory, true);
        }
    }
}

void SemanticAnalyser::addError(int num) {
    errors.push_back("\x1b[31mERROR:\x1b[0m " + std::to_string(num));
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
            std::cout << "\x1b[31mERROR:\x1b[0m No main procedure." << std::endl;
            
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
        if(ptr->declarations != nullptr){
            recursiveAnalyser(ptr->declarations, memory);
        }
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
        if(ptr->isArray){
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->argumentName), ptr->isArray, false, std::numeric_limits<long long>::min(), std::numeric_limits<long long>::max(), true));
        }
        else{
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->argumentName), ptr->isArray, false, 1, -1, true));
        }
        memory->calls[memory->stacks.size() - 1].push_back(ProcCallRow(*(ptr->argumentName), ptr->isArray));
    }
    else if(curr_type == "MainNode"){
        std::cout << "#" << curr_type << std::endl;
        const MainNode* ptr = dynamic_cast<const MainNode*>(curr);
        memory->names.push_back("main");
        memory->stacks.emplace_back();
        memory->calls.emplace_back();
        if(ptr->decl != nullptr){
            recursiveAnalyser(ptr->decl, memory);
        }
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
        bool wasCreate;
        std::vector<VariableRow>::iterator it = memory->findInStacks(*(ptr->iterator));
        if(it == memory->stacks[memory->stacks.size() - 1].end()){
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->iterator), false, true, 1, -1, true));
            wasCreate = true;
        }
        else if(it->isIterator == true){
            std::cout << "\x1b[31mERROR:\x1b[0m Iterator can not be used in two loops at the same time." << std::endl;
        }
        else if(it->isArray == true){
            std::cout << "\x1b[31mERROR:\x1b[0m Iterator can not be an array." << std::endl;
        }
        else{
            it->isIterator = true;
            it->hasValue = true;
            wasCreate = false;
        }
        //wykonanie bloku kodu
        recursiveAnalyser(ptr->commands, memory);
        //usunięcie iteratora po zakończeniu pętli
        if(!wasCreate){
            it->isIterator = false;
        }
        else{
            memory->stacks[memory->stacks.size() - 1].pop_back();
        }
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
        bool wasCreate;
        std::vector<VariableRow>::iterator it = memory->findInStacks(*(ptr->iterator));
        if(it == memory->stacks[memory->stacks.size() - 1].end()){
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->iterator), false, true, 1, -1, true));
            wasCreate = true;
        }
        else if(it->isIterator == true){
            std::cout << "\x1b[31mERROR:\x1b[0m Iterator can not be used in two loops at the same time." << std::endl;
        }
        else if(it->isArray == true){
            std::cout << "\x1b[31mERROR:\x1b[0m Iterator can not be an array." << std::endl;
        }
        else{
            it->isIterator = true;
            it->hasValue = true;
            wasCreate = false;
        }
        //wykonanie bloku kodu
        recursiveAnalyser(ptr->commands, memory);
        //usunięcie iteratora po zakończeniu pętli
        if(!wasCreate){
            it->isIterator = false;
        }
        else{
            memory->stacks[memory->stacks.size() - 1].pop_back();
        }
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
            std::cout << "\x1b[31mERROR:\x1b[0m Unknown procedure name." << std::endl;
        }
        else if(it == memory->names.end() - 1){
            std::cout << "\x1b[31mERROR:\x1b[0m Recursive call is not allowed." << std::endl;
        }
        else{
            size_t index = std::distance(memory->names.begin(), it);
            if(memory->calls[index].size() != ptr->arguments->args.size()){
                std::cout << "\x1b[31mERROR:\x1b[0m Wrong number of parameters." << std::endl;
            }
            else{
                for(int i = 0; i < ptr->arguments->args.size(); i++){
                    const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(ptr->arguments->args[i]);
                    callTypeCheck(tmp, memory, index, i);
                }
            }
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
        if(ptr->array == false){
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->identifier->name), false, false, ptr->arrayBegin, ptr->arrayEnd, false));
        }
        else{
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->identifier->name), true, false, ptr->arrayBegin, ptr->arrayEnd, false));
            if(ptr->arrayBegin > ptr->arrayEnd){
                std::cout << "\x1b[31mERROR:\x1b[0m Invalid array parameters." << std::endl;
                //FAILS
            }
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
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
    }
}

bool SemanticAnalyser::runSemanticAnalyser(ProgramNode * root, Memory * memory) {
    recursiveAnalyser(root, memory);
    if(memory->checkDuplicates()) { std::cout << "\x1b[31mERROR:\x1b[0m Variables and procedures names must be unique." << std::endl; }
    if(errors.empty()) { return true; }
    else { printErrors(); return false; }
}
