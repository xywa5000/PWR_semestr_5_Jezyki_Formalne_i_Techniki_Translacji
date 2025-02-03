#include <memory>
#include <vector>
#include <string>
#include <limits>
#include <iostream>
#include <algorithm>
#include <unordered_set>
#include "memory_allocator.hpp"
#include "semantic_analyser.hpp"
#include "memory_array.hpp"
#include "code_generator.hpp"


void CodeGenerator::printCode() {
    for(const auto& row : code){
        std::cout << "num: " << row.num << "; ";
        std::cout << "proc: " << row.proc << "; ";
        std::cout << "instruction: " << row.instruction << "; ";
        std::cout << "argument: " << row.argument << ";" << std::endl;
    }
}

void CodeGenerator::printFinalCode() {
    bool flag = false;
    long long counter = 0;
    for(const auto& row : code_final){
        if(flag){
            std::cout << counter << ": ";
            counter++;
        }
        std::cout << row.instruction << " ";
        std::cout << row.argument << std::endl;
    }
}

long long CodeGenerator::setIterator() {
    current_instruction++;
    return current_instruction - 1;
}

void CodeGenerator::transformToFinal() {
    for(const auto& row : code){
        if(row.proc == "init" && row.instruction == "JUMP"){
            code_final.push_back(CodeFinalRow(row.instruction, findFirstWithLabel("main") - row.num));
        }
        else{
            code_final.push_back(CodeFinalRow(row.instruction, row.argument));
        }
    }
}

long long CodeGenerator::findFirstWithLabel(std::string label) {
    for(const auto& row : code){
        if(row.proc == label){
            return row.num;
        }
    }
    return 0;
}

bool isLowercase(const std::string& str) {
    return std::all_of(str.begin(), str.end(), [](char c) { return c >= 'a' && c <= 'z'; });
}

long long findNameInFunction(MemoryArray* memory_array, const std::string& proc, int n){
    long long index = 0;
    std::cout << proc << std::endl;
    for(const auto& row : memory_array->memory_array){
        if(proc == row.proc && row.name != "BEGIN" && row.name != "ADRES" && row.name != "RTRN"){
            index++;
        }
        if(index == n + 1){
            std::cout << row.num << std::endl;
            return row.num;
        }
    }
    std::cout << "ERROR!!! " << n << std::endl;
    return 0;
}

std::vector<ArrayRow>::iterator findNthByProc(MemoryArray* memory_array, const std::string& proc, int n) {
    int count = 0;
    return std::find_if(memory_array->memory_array.begin(), memory_array->memory_array.end(), [&proc, &count, n](const ArrayRow& row) {
        if (row.proc == proc && isLowercase(row.name)) {
            return count++ == n;  // Zwracamy true dla n-tego pasującego elementu
        }
        std::cout << "ERROR!!!" << std::endl;
        return false;
    });
}

std::vector<ArrayRow>::iterator CodeGenerator::findInArrayRow(std::string name, std::string proc, MemoryArray* memory_array) {
    auto it = std::find_if(memory_array->memory_array.begin(), memory_array->memory_array.end(), [&name, &proc](const ArrayRow& row) {
            return row.name == name && row.proc == proc;
        });
}

std::vector<ArrayRow>::iterator findByNumber(long long num, MemoryArray* memory_array) {
    auto it = std::find_if(memory_array->memory_array.begin(), memory_array->memory_array.end(), [&num](const ArrayRow& row) {
            return row.num == num;
        });
}

CodeRow::CodeRow(long long num, std::string proc, std::string instruction, long long argument)
    : num(num), proc(proc), instruction(instruction), argument(argument) {}

CodeFinalRow::CodeFinalRow(std::string instruction, long long argument)
    : instruction(instruction), argument(argument) {}



void CodeGenerator::recursiveCodeGenerator(NodeAST * curr, MemoryArray * memory_array, std::string curr_proc) {

    std::string curr_type = curr->type();
    
    if(curr_type == "ProgramNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProgramNode* ptr = dynamic_cast<const ProgramNode*>(curr);
        for(const auto& row : memory_array->memory_array){
            if(row.isShare == false && row.isArray == true && row.hasValue == true && row.name == "BEGIN"){
                code.push_back(CodeRow(setIterator(), "init", "SET", row.value));
                code.push_back(CodeRow(setIterator(), "init", "STORE", row.num));
            }
            if(row.isShare == false && row.isArray == true && row.hasValue == true && row.name == "ADRES"){
                code.push_back(CodeRow(setIterator(), "init", "SET", row.num + 2));
                code.push_back(CodeRow(setIterator(), "init", "STORE", row.num));
            }
        }
        code.push_back(CodeRow(setIterator(), "init", "JUMP", NULL));
        if(ptr->procedures != nullptr){
            recursiveCodeGenerator(ptr->procedures, memory_array, curr_proc);
        }
        recursiveCodeGenerator(ptr->mainBlock, memory_array, "main");
    }
    else if(curr_type == "ProceduresNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProceduresNode* ptr = dynamic_cast<const ProceduresNode*>(curr);
        if(!ptr->procedures.empty()){
            for (ProcedureNode* procedure : ptr->procedures) {
                recursiveCodeGenerator(procedure, memory_array, curr_proc);
            }
        }
    }
    else if(curr_type == "ProcedureNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProcedureNode* ptr = dynamic_cast<const ProcedureNode*>(curr);
        recursiveCodeGenerator(ptr->commands, memory_array, *(ptr->arguments->name));
        std::vector<ArrayRow>::iterator it = findInArrayRow("RTRN", *(ptr->arguments->name), memory_array);
        code.push_back(CodeRow(setIterator(), *(ptr->arguments->name), "RTRN", it->num));
    }
    else if(curr_type == "ProcedureHeadNode"){
        std::cout << "#" << curr_type << std::endl;
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "ArgumentsNode"){
        std::cout << "#" << curr_type << std::endl;
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
}
    else if(curr_type == "ArgumentNode"){
        std::cout << "#" << curr_type << std::endl;
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
}
    else if(curr_type == "MainNode"){
        std::cout << "#" << curr_type << std::endl;
        const MainNode* ptr = dynamic_cast<const MainNode*>(curr);
        recursiveCodeGenerator(ptr->body, memory_array, curr_proc);
        code.push_back(CodeRow(setIterator(), curr_proc, "HALT", NULL));
    }
    else if(curr_type == "DeclarationsNode"){
        std::cout << "#" << curr_type << std::endl;
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "AssignmentNode"){
        std::cout << "#" << curr_type << std::endl;
        const AssignmentNode* ptr = dynamic_cast<const AssignmentNode*>(curr);
    }
    else if(curr_type == "IfNode"){
        std::cout << "#" << curr_type << std::endl;
        const IfNode* ptr = dynamic_cast<const IfNode*>(curr);
    }
    else if(curr_type == "WhileNode"){
        std::cout << "#" << curr_type << std::endl;
        const WhileNode* ptr = dynamic_cast<const WhileNode*>(curr);
    }
    else if(curr_type == "ForDownNode"){
        std::cout << "#" << curr_type << std::endl;
        const ForDownNode* ptr = dynamic_cast<const ForDownNode*>(curr);
    }
    else if(curr_type == "ForUpNode"){
        std::cout << "#" << curr_type << std::endl;
        const ForUpNode* ptr = dynamic_cast<const ForUpNode*>(curr);
    }
    else if(curr_type == "RepeatUntilNode"){
        std::cout << "#" << curr_type << std::endl;
        const RepeatUntilNode* ptr = dynamic_cast<const RepeatUntilNode*>(curr);
    }
    else if(curr_type == "ProcedureCallNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProcedureCallNode* ptr = dynamic_cast<const ProcedureCallNode*>(curr);
        std::string call_name = *(ptr->procedureName);
        //test
        for(int i = 0; i < ptr->arguments->args.size(); i++){
            const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(ptr->arguments->args[i]);
            std::cout << *(tmp->name) << std::endl;
        }
        //end
        for(int i = 0; i < ptr->arguments->args.size(); i++){
            const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(ptr->arguments->args[i]);
            std::vector<ArrayRow>::iterator it_call = findInArrayRow(*(tmp->name), curr_proc, memory_array);
            /*
            std::vector<ArrayRow>::iterator it_proc = findNthByProc(memory_array, call_name, i);
            if(it_call->isShare == false && it_call->isArray == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", it_call->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc->num));
            }
            else if(it_call->isShare == true && it_call->isArray == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_call->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc->num));
            }
            else if(it_call->isShare == false && it_call->isArray == true){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", it_call->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc->num)); //tu błąd!!!
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", it_call->num - 1));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc->num - 1));
            }
            else{ //it_call->isShare == true && it_call->isArray == true
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_call->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_call->num - 1));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc->num - 1));
            }
            */
           //begin test
           long long it_proc = findNameInFunction(memory_array, call_name, i);
           if(it_call->isShare == false && it_call->isArray == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", it_call->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc));
            }
            else if(it_call->isShare == true && it_call->isArray == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_call->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc));
            }
            else if(it_call->isShare == false && it_call->isArray == true){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", it_call->num - 2));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc)); //tu błąd!!!
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", it_call->num - 1));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc - 1));
            }
            else{ //it_call->isShare == true && it_call->isArray == true
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_call->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc));
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_call->num - 1));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", it_proc - 1));
            }
            //end test
        }
        code.push_back(CodeRow(setIterator(), curr_proc, "SET", current_instruction + 3));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", findInArrayRow("RTRN", call_name, memory_array)->num));
        code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", findFirstWithLabel(call_name) - current_instruction));
    }
    else if(curr_type == "ProcedureCallArguments"){
        std::cout << "#" << curr_type << std::endl;
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "WriteNode"){
        std::cout << "#" << curr_type << std::endl;
        const WriteNode* ptr = dynamic_cast<const WriteNode*>(curr);
        if(ptr->expression->type() == "ValueNode"){
            const ValueNode* it = dynamic_cast<const ValueNode*>(ptr->expression);
            code.push_back(CodeRow(setIterator(), curr_proc, "SET", it->value));
            code.push_back(CodeRow(setIterator(), curr_proc, "PUT", 0));
        }
        else{
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->expression);
            std::vector<ArrayRow>::iterator it = findInArrayRow(*(argument->name), curr_proc, memory_array);
            if(argument->index == nullptr){
                //variable
                if(it->isShare == false){
                    code.push_back(CodeRow(setIterator(), curr_proc, "PUT", it->num));
                }
                else{
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "PUT", 0));
                }
            }
            else{
                //array
                if(argument->index->type() == "ValueNode"){
                    const ValueNode* index = dynamic_cast<const ValueNode*>(argument->index);
                    if(it->isShare == false){
                        code.push_back(CodeRow(setIterator(), curr_proc, "SET", index->value));
                        code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                        //code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", 0));
                        code.push_back(CodeRow(setIterator(), curr_proc, "PUT", 0));
                    }
                    else{
                        code.push_back(CodeRow(setIterator(), curr_proc, "SET", index->value));
                        code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                        //code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", 0));
                        code.push_back(CodeRow(setIterator(), curr_proc, "PUT", 0));
                    }
                }
                else{
                    const IdentifierNode* index = dynamic_cast<const IdentifierNode*>(argument->index);
                    std::vector<ArrayRow>::iterator it_index = findInArrayRow(*(index->name), curr_proc, memory_array);
                    if(it->isShare == false){
                        if(it_index->isShare == false){
                            //tab: local
                            //index: local
                            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_index->num));
                            code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                            code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                            code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", 0));
                            code.push_back(CodeRow(setIterator(), curr_proc, "PUT", 0));
                        }
                        else{
                            //tab: local
                            //index: shared
                            code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it_index->num));
                            code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                            code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                            code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", 0));
                            code.push_back(CodeRow(setIterator(), curr_proc, "PUT", 0));
                        }
                    }
                    else{
                        if(it_index->isShare == false){
                            //tab: shared
                            //index: local
                            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_index->num));
                            code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                            code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                            code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", 0));
                            code.push_back(CodeRow(setIterator(), curr_proc, "PUT", 0));
                        }
                        else{
                            //tab: shared
                            //index: shared
                            code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it_index->num));
                            code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                            code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                            code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", 0));
                            code.push_back(CodeRow(setIterator(), curr_proc, "PUT", 0));
                        }
                    }
                }
            }
        }
    }
    else if(curr_type == "ReadNode"){
        std::cout << "#" << curr_type << std::endl;
        const ReadNode* ptr = dynamic_cast<const ReadNode*>(curr);
        const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->identifier);
        std::vector<ArrayRow>::iterator it = findInArrayRow(*(argument->name), curr_proc, memory_array);
        if(it->isArray == false){
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "GET", it->num));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "GET", 0));
                code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", it->num));
            }
        }
        else{
            if(argument->index->type() == "ValueNode"){
                const ValueNode* index = dynamic_cast<const ValueNode*>(argument->index);
                // READ argument[index]
                if(it->isShare == false){
                    code.push_back(CodeRow(setIterator(), curr_proc, "SET", index->value));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "GET", 0));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
                }
                else{
                    code.push_back(CodeRow(setIterator(), curr_proc, "SET", index->value));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "GET", 0));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
                }
            }
            else{
                const IdentifierNode* index = dynamic_cast<const IdentifierNode*>(argument->index);
                std::vector<ArrayRow>::iterator it_index = findInArrayRow(*(index->name), curr_proc, memory_array);
                if(it->isShare == false){
                    if(it_index->isShare == false){
                        //tab: local
                        //index: local
                        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_index->num));
                        code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "GET", 0));
                        code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
                    }
                    else{
                        //tab: local
                        //index: shared
                        code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it_index->num));
                        code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "GET", 0));
                        code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
                    }
                }
                else{
                    if(it_index->isShare == false){
                        //tab: shared
                        //index: local
                        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_index->num));
                        code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "GET", 0));
                        code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
                    }
                    else{
                        //tab: shared
                        //index: shared
                        code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it_index->num));
                        code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
                        code.push_back(CodeRow(setIterator(), curr_proc, "GET", 0));
                        code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
                    }
                }
            }
        }
    }
    else if(curr_type == "CommandsNode"){
        std::cout << "#" << curr_type << std::endl;
        const CommandsNode* ptr = dynamic_cast<const CommandsNode*>(curr);
        if(!ptr->body.empty()){
            for(int i = 0; i < ptr->body.size(); i++){
                recursiveCodeGenerator(ptr->body[i], memory_array, curr_proc);
            }
        }
    }
    else if(curr_type == "DeclarationNode"){
        std::cout << "#" << curr_type << std::endl;
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "ConditionNode"){
        std::cout << "#" << curr_type << std::endl;
        const ConditionNode* ptr = dynamic_cast<const ConditionNode*>(curr);
    }
    else if(curr_type == "BinaryExpressionNode"){
        std::cout << "#" << curr_type << std::endl;
        const BinaryExpressionNode* ptr = dynamic_cast<const BinaryExpressionNode*>(curr);
    }
    else if(curr_type == "IdentifierNode"){
        std::cout << "#" << curr_type << std::endl;
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "ValueNode"){
        std::cout << "#" << curr_type << std::endl;
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else{
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
    }
}

void CodeGenerator::runCodeGenerator(ProgramNode * root, MemoryArray * memory_array) {
    recursiveCodeGenerator(root, memory_array, "");
    printCode();
    transformToFinal();
    printFinalCode();
}
