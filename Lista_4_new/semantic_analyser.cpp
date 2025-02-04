#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
#include <limits>
#include "memory_allocator.hpp"
#include "ast_tree.hpp"
#include "semantic_analyser.hpp"

void SemanticAnalyser::addError(std::string error) {
    errors.push_back("\x1b[31mERROR:\x1b[0m " + error);
}

void SemanticAnalyser::printErrors() {
    for(const auto &msg : errors){
        std::cout << msg << std::endl;
    }
}

void SemanticAnalyser::controlInOut(std::vector<VariableRow>::iterator it, Memory* memory, bool isIn) {
    if(it->firstIn == false && it->firstOut == false){
        if(isIn) it->firstIn = true;
        else it->firstOut = true;
    }
}

void SemanticAnalyser::readTypeCheck(const IdentifierNode* argument, Memory* memory) {
    std::vector<VariableRow>::iterator it = memory->findInStacks(*(argument->name));

    if (it != memory->stacks[memory->stacks.size() - 1].end()){
        if(it->isArray == true){
            if(argument->index == nullptr){
                addError("No given array index.");
            }
            else if(argument->index->type() == "ValueNode"){
                const ValueNode* value = dynamic_cast<const ValueNode*>(argument->index);
                if(value->value >= it->begin && value->value <= it->end){
                    it->hasValue = true;
                }
                else{
                    addError("Given index is out of range.");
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
                        addError("Variable given as an index has no value.");
                    }
                }
                else{
                    addError("Unknown variable argument name.");
                }
            }
        }
        else{
            if(it->isIterator == true){
                addError("Iterator cannot be modified.");
            }
            else if(argument->index == nullptr){
                it->hasValue = true;
            }
            else{
                addError("Variable is not an array.");
            }
        }
        controlInOut(it, memory, true);
    } 
    else{
        addError("Unknown variable name.");
    }
}

void SemanticAnalyser::writeTypeCheck(const IdentifierNode* argument, Memory* memory) {
    std::vector<VariableRow>::iterator it = memory->findInStacks(*(argument->name));
    if(it == memory->stacks[memory->stacks.size() - 1].end()){
        addError("Unknown variable name.");
    }
    else{
        if(it->isArray == true){
            if(argument->index == nullptr){
                addError("No given array index.");
            }
            else if(argument->index->type() == "ValueNode"){
                const ValueNode* value = dynamic_cast<const ValueNode*>(argument->index);
                if(value->value < it->begin || value->value > it->end){
                    addError("Given index is out of range.");
                }
            }
            else{
                const IdentifierNode* variable = dynamic_cast<const IdentifierNode*>(argument->index);
                std::vector<VariableRow>::iterator it_argument = memory->findInStacks(*(variable->name));
                if (it_argument == memory->stacks[memory->stacks.size() - 1].end()){
                    addError("Unknown variable argument name.");
                }
                else if(it_argument->hasValue == false){
                        addError("Variable given as an index has no value.");
                }
            }
        }
        else{
            if(argument->index != nullptr){
                addError("Variable is not an array.");
            }
            else if(it->hasValue == false){
                addError("Variable has no value.");
            }
        }
        controlInOut(it, memory, false);
    }
}

void SemanticAnalyser::callTypeCheck(const IdentifierNode* argument, Memory* memory, size_t index, int i) {
    std::vector<VariableRow>::iterator it_in_call = memory->findInStacks(*(argument->name));
    //Sprawdzenie czy zmienna istnieje
    if(it_in_call == memory->stacks[memory->stacks.size() - 1].end()){
        addError("Unknown argument name.");
    }
    else{
        //Sprawdzenie zgodności typów
        if(it_in_call->isArray == true && !memory->calls[index][i].isArray){
            addError("An variable is required as an argument.");
        }
        else if(it_in_call->isArray == false && memory->calls[index][i].isArray){
            addError("An array is required as an argument.");
        }
        //Sprawdzenie zgodności inicjalizacji zmiennych
        std::string tmp = memory->calls[index][i].varName;
        std::vector<VariableRow>::iterator it_in_proc = std::find_if(memory->stacks[index].begin(), memory->stacks[index].end(), [&tmp](const VariableRow& row) {
                return row.name == tmp;
        });
        if(it_in_proc->firstOut == true && it_in_call->hasValue == false && !it_in_call->isArray){
            addError("This argument must have value.");
        }
        //Sprawdzenie inicjalizacji w procedurze
        if(it_in_call->hasValue == false && it_in_proc->hasValue == true && !it_in_call->isArray){
            it_in_call->hasValue = true;
            controlInOut(it_in_call, memory, true);
        }
    }
}

void SemanticAnalyser::recursiveAnalyser(NodeAST * curr, Memory * memory) {
    std::string curr_type = curr->type();
    if(curr_type == "ProgramNode"){
        const ProgramNode* ptr = dynamic_cast<const ProgramNode*>(curr);
        if(ptr->procedures != nullptr){
            recursiveAnalyser(ptr->procedures, memory);
        }
        if(ptr->mainBlock != nullptr){
            recursiveAnalyser(ptr->mainBlock, memory);
        }
        else{
            addError("No main procedure.");
        }
    }
    else if(curr_type == "ProceduresNode"){
        const ProceduresNode* ptr = dynamic_cast<const ProceduresNode*>(curr);
        if(!ptr->procedures.empty()){
            for (ProcedureNode* procedure : ptr->procedures) {
                recursiveAnalyser(procedure, memory);
            }
        }
    }
    else if(curr_type == "ProcedureNode"){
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
        const ProcedureHeadNode* ptr = dynamic_cast<const ProcedureHeadNode*>(curr);
        memory->names.push_back(*(ptr->name));
        recursiveAnalyser(ptr->arguments, memory);
    }
    else if(curr_type == "ArgumentsNode"){
        const ArgumentsNode* ptr = dynamic_cast<const ArgumentsNode*>(curr);
        if(!ptr->arguments.empty()){
            for (ArgumentNode* argument : ptr->arguments) {
                recursiveAnalyser(argument, memory);
            }
        } 
    }
    else if(curr_type == "ArgumentNode"){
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
        const DeclarationsNode* ptr = dynamic_cast<const DeclarationsNode*>(curr);
        if(!ptr->declarations.empty()){
            for (DeclarationNode* variable : ptr->declarations) {
                recursiveAnalyser(variable, memory);
            }
        }
    }
    else if(curr_type == "AssignmentNode"){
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
        const IfNode* ptr = dynamic_cast<const IfNode*>(curr);
        recursiveAnalyser(ptr->condition, memory);
        recursiveAnalyser(ptr->thenCommands, memory);
        if(ptr->elseCommands != nullptr){
            recursiveAnalyser(ptr->elseCommands, memory);
        }
    }
    else if(curr_type == "WhileNode"){
        const WhileNode* ptr = dynamic_cast<const WhileNode*>(curr);
        recursiveAnalyser(ptr->condition, memory);
        recursiveAnalyser(ptr->commands, memory);
    }
    else if(curr_type == "ForDownNode"){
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
            addError("Iterator can not be used in two loops at the same time.");
        }
        else if(it->isArray == true){
            addError("Iterator can not be an array.");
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
            addError("Iterator can not be used in two loops at the same time.");
        }
        else if(it->isArray == true){
            addError("Iterator can not be an array.");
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
        const RepeatUntilNode* ptr = dynamic_cast<const RepeatUntilNode*>(curr);
        recursiveAnalyser(ptr->commands, memory);
        recursiveAnalyser(ptr->condition, memory);
    }
    else if(curr_type == "ProcedureCallNode"){
        const ProcedureCallNode* ptr = dynamic_cast<const ProcedureCallNode*>(curr);
        std::vector<std::string>::iterator it = memory->findInNames(*(ptr->procedureName));
        if(it == memory->names.end()){
            addError("Unknown procedure name.");
        }
        else if(it == memory->names.end() - 1){
            addError("Recursive call is not allowed.");
        }
        else{
            size_t index = std::distance(memory->names.begin(), it);
            if(memory->calls[index].size() != ptr->arguments->args.size()){
                addError("Wrong number of parameters.");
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
        //not used
    }
    else if(curr_type == "WriteNode"){
        const WriteNode* ptr = dynamic_cast<const WriteNode*>(curr);
        if(ptr->expression->type() != "ValueNode"){
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->expression);
            writeTypeCheck(argument,memory);
        }
    }
    else if(curr_type == "ReadNode"){
        const ReadNode* ptr = dynamic_cast<const ReadNode*>(curr);
        const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->identifier);
        readTypeCheck(argument, memory);
    }
    else if(curr_type == "CommandsNode"){
        const CommandsNode* ptr = dynamic_cast<const CommandsNode*>(curr);
        if(!ptr->body.empty()){
            for(int i = 0; i < ptr->body.size(); i++){
                recursiveAnalyser(ptr->body[i], memory);
            }
        }
    }
    else if(curr_type == "DeclarationNode"){
        const DeclarationNode* ptr = dynamic_cast<const DeclarationNode*>(curr);
        if(ptr->array == false){
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->identifier->name), false, false, ptr->arrayBegin, ptr->arrayEnd, false));
        }
        else{
            memory->stacks[memory->stacks.size() - 1].push_back(VariableRow(*(ptr->identifier->name), true, false, ptr->arrayBegin, ptr->arrayEnd, false));
            if(ptr->arrayBegin > ptr->arrayEnd){
                addError("Invalid array parameters.");
            }
        }
    }
    else if(curr_type == "ConditionNode"){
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
        //not used
    }
    else if(curr_type == "ValueNode"){ 
        //not used
    }
    else{
        addError("Unknown node type.");
    }
}

bool SemanticAnalyser::runSemanticAnalyser(ProgramNode * root, Memory * memory) {
    std::cout << "\x1b[34mSemantic Analyser is running...\x1b[0m" << std::endl;
    recursiveAnalyser(root, memory);
    if(memory->checkDuplicates()){ addError("Variables and procedures names must be unique."); }
    if(errors.empty()){
        std::cout << "\x1b[32mSemantic Analysis completed.\x1b[0m" << std::endl << std::endl;
        return true;
    }
    else{
        printErrors();
        return false;
    }
}
