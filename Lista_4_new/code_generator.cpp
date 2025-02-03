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

// TODO: to verify
std::string nextLabel(std::string label) {
    int n = label.size();
    int i = n - 1;
    while (i >= 0 && label[i] == 'Z') {
        label[i] = 'A';
        --i;
    }
    if (i >= 0) {
        label[i]++;
    } else {
        label = 'A' + label;
    }
    return label;
}

void CodeGenerator::printIntermediateCode() {
    for(const auto& row : code_intermediate){
        std::cout << "num: " << row.num << "; ";
        std::cout << "proc: " << row.proc << "; ";
        std::cout << "ET_in: " << row.ET_in << "; ";
        std::cout << "instruction: " << row.instruction << "; ";
        std::cout << "argument: " << row.argument << ";";
        std::cout << "ET_out: " << row.ET_out << ";" << std::endl;
    }
}

void CodeGenerator::printFinalCode() {
    for(const auto& row : code_final){
        std::cout << row.instruction << " ";
        std::cout << row.argument << std::endl;
    }
}

void CodeGenerator::transformIntermediateToFinal() {
    for(const auto& row : code_intermediate){
        if(row.proc == "init" && row.instruction == "JUMP"){
            code_final.push_back(CodeFinalRow(row.instruction, findFirstWithLabel("main") - row.num));
            std::cout << "HEEEEEEJ" <<std::endl;
        }
        else{
            code_final.push_back(CodeFinalRow(row.instruction, row.argument));
        }
        
    }
}

long long CodeGenerator::findFirstWithLabel(std::string label) {
    for(const auto& row : code_intermediate){
        if(row.proc == label){
            return row.num;
        }
    }
    return 0;
}

bool isLowercase(const std::string& str) {
    return std::all_of(str.begin(), str.end(), [](char c) { return c >= 'a' && c <= 'z'; });
}

std::vector<ArrayRow>::iterator findNthByProc(MemoryArray* memory_array, const std::string& proc, int n) {
    int count = 0;
    return std::find_if(memory_array->memory_array.begin(), memory_array->memory_array.end(), [&proc, &count, n](const ArrayRow& row) {
        if (row.proc == proc && isLowercase(row.name)) {
            return count++ == n;  // Zwracamy true dla n-tego pasującego elementu
        }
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

CodeIntermediateRow::CodeIntermediateRow(long long num, std::string ET_in, std::string instruction, std::string ET_out, long long argument, std::string proc)
    : num(num), ET_in(ET_in), instruction(instruction), ET_out(ET_out), argument(argument), proc(proc) {}

CodeFinalRow::CodeFinalRow(std::string instruction, long long argument)
    : instruction(instruction), argument(argument) {}

void CodeGenerator::recursiveIntermediateCodeGenerator(NodeAST * curr, MemoryArray * memory_array, std::string curr_proc) {
    std::string curr_type = curr->type();
    if(curr_type == "ProgramNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProgramNode* ptr = dynamic_cast<const ProgramNode*>(curr);
        code_intermediate.push_back(CodeIntermediateRow(-1, "", "", "", NULL, ""));
        for(const auto& row : memory_array->memory_array){
            if(row.share == false && row.isArray == true){
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SET", "", row.val, "init"));
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", row.num, "init"));
            }
        }
        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "JUMP", "", NULL, "init"));
        if(ptr->procedures != nullptr){
            recursiveIntermediateCodeGenerator(ptr->procedures, memory_array, curr_proc);
        }
        recursiveIntermediateCodeGenerator(ptr->mainBlock, memory_array, "main");
    }
    else if(curr_type == "ProceduresNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProceduresNode* ptr = dynamic_cast<const ProceduresNode*>(curr);
        if(!ptr->procedures.empty()){
            for (ProcedureNode* procedure : ptr->procedures) {
                recursiveIntermediateCodeGenerator(procedure, memory_array, curr_proc);
            }
        }
    }
    else if(curr_type == "ProcedureNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProcedureNode* ptr = dynamic_cast<const ProcedureNode*>(curr);
        recursiveIntermediateCodeGenerator(ptr->commands, memory_array, *(ptr->arguments->name));
        std::vector<ArrayRow>::iterator it = findInArrayRow("RTRN", *(ptr->arguments->name), memory_array);
        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "RTRN", "", it->num, *(ptr->arguments->name)));
    }
    else if(curr_type == "ProcedureHeadNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProcedureHeadNode* ptr = dynamic_cast<const ProcedureHeadNode*>(curr);
        //not used
    }
    else if(curr_type == "ArgumentsNode"){
        std::cout << "#" << curr_type << std::endl;
        const ArgumentsNode* ptr = dynamic_cast<const ArgumentsNode*>(curr);
        //not used
}
    else if(curr_type == "ArgumentNode"){
        std::cout << "#" << curr_type << std::endl;
        const ArgumentNode* ptr = dynamic_cast<const ArgumentNode*>(curr);
        //not used
}
    else if(curr_type == "MainNode"){
        std::cout << "#" << curr_type << std::endl;
        const MainNode* ptr = dynamic_cast<const MainNode*>(curr);
        recursiveIntermediateCodeGenerator(ptr->body, memory_array, curr_proc);
        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "HALT", "", NULL, curr_proc));
    }
    else if(curr_type == "DeclarationsNode"){
        std::cout << "#" << curr_type << std::endl;
        const DeclarationsNode* ptr = dynamic_cast<const DeclarationsNode*>(curr);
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
        for(int i = 0; i < ptr->arguments->args.size(); i++){
            const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(ptr->arguments->args[i]);
            std::vector<ArrayRow>::iterator it_call = findInArrayRow(*(tmp->name), curr_proc, memory_array);
            std::vector<ArrayRow>::iterator it_proc = findNthByProc(memory_array, call_name, i);
            if(it_call->share == false){
                it_proc->val = it_call->num;
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SET", "", it_call->num, curr_proc));
            }
            else{
                it_proc->val = it_call->val;
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", it_call->num, curr_proc));
            }
            code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", it_proc->num, curr_proc));
            if(it_call->isArray == true){
                if(it_call->share == false){
                    std::vector<ArrayRow>::iterator it_call_begin = findInArrayRow(*(tmp->name) + "BEGIN", curr_proc, memory_array);
                    std::vector<ArrayRow>::iterator it_proc_begin = findInArrayRow(it_proc->name + "BEGIN", call_name, memory_array);
                    it_proc_begin->val = it_call_begin->val;
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOAD", "", it_call_begin->num, curr_proc));
                }
                else{
                    std::vector<ArrayRow>::iterator it_call_begin = findInArrayRow(*(tmp->name) + "BEGIN", curr_proc, memory_array);
                    std::vector<ArrayRow>::iterator it_proc_begin = findInArrayRow(it_proc->name + "BEGIN", call_name, memory_array);
                    it_proc_begin->val = it_call_begin->val;
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", it_call_begin->num, curr_proc));
                }
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", it_proc->num - 1, curr_proc));
            }
        }
        std::vector<ArrayRow>::iterator it = findInArrayRow("RTRN", call_name, memory_array);
        it->val = code_intermediate.size() + 2;
        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SET", "", code_intermediate.size() + 2, curr_proc));
        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", it->num, curr_proc));
        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "JUMP", "", findFirstWithLabel(call_name) - (code_intermediate[code_intermediate.size() - 1].num + 1), curr_proc));
        
        
    }
    else if(curr_type == "ProcedureCallArguments"){
        std::cout << "#" << curr_type << std::endl;
        //not used
    }
    else if(curr_type == "WriteNode"){
        std::cout << "#" << curr_type << std::endl;
        const WriteNode* ptr = dynamic_cast<const WriteNode*>(curr);
        if(ptr->expression->type() == "ValueNode"){
            const ValueNode* tmp = dynamic_cast<const ValueNode*>(ptr->expression);
            code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SET", "", tmp->value, curr_proc));
            code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", 0, curr_proc));
        }
        else{
            const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->expression);
            std::vector<ArrayRow>::iterator it = findInArrayRow(*(argument->name), curr_proc, memory_array);
            if(it->isArray == false){
                //variable:
                if(it->share == false){
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", it->num, curr_proc));
                }
                else{
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", it->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", 0, curr_proc));
                }
            }
            else{
                //array:
                //not share + val
                if(it->share == false && argument->index->type() == "ValueNode"){
                    const ValueNode* tmp = dynamic_cast<const ValueNode*>(argument->index);
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", it->num + tmp->value - it->begin, curr_proc));
                }
                //share + val
                else if(it->share == true && argument->index->type() == "ValueNode"){
                    const ValueNode* tmp = dynamic_cast<const ValueNode*>(argument->index);
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SET", "", tmp->value, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADDI", "", it->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUBI", "", it->num - 1, curr_proc));
                    //code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", 0, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", 0, curr_proc));
                }
                //not share + var
                else if(it->share == false && argument->index->type() == "IdentifierNode"){
                    const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(argument->index);
                    std::vector<ArrayRow>::iterator it_tmp = findInArrayRow(*(tmp->name), curr_proc, memory_array);
                    if(it_tmp->share == false){
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOAD", "", it->num, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADD", "", it_tmp->num, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUB", "", it->num - 1, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", 0, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", 0, curr_proc));
                    }
                    else{
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOAD", "", it->num, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADDI", "", it_tmp->num, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUB", "", it->num - 1, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", 0, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", 0, curr_proc));

                    }
                }
                //share + var
                else if(it->share == true && argument->index->type() == "IdentifierNode"){
                    const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(argument->index);
                    std::vector<ArrayRow>::iterator it_tmp = findInArrayRow(*(tmp->name), curr_proc, memory_array);
                    if(it_tmp->share == false){
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", it->num, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADD", "", it_tmp->num, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUBI", "", it->num - 1, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", 0, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", 0, curr_proc));
                    }
                    else{
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", it->num, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADDI", "", it_tmp->num, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUBI", "", it->num - 1, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", 0, curr_proc));
                        code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "PUT", "", 0, curr_proc));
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
            if(it->share == false){
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "GET", "", it->num, curr_proc));
            }
            else{
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "GET", "", 0, curr_proc));
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STOREI", "", it->num, curr_proc));
            }
        }
        else{
            //array:
            //not share + val
            if(it->share == false && argument->index->type() == "ValueNode"){
                const ValueNode* tmp = dynamic_cast<const ValueNode*>(argument->index);
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "GET", "", it->num + tmp->value - it->begin, curr_proc));
            }
            //share + val
            else if(it->share == true && argument->index->type() == "ValueNode"){
                const ValueNode* tmp = dynamic_cast<const ValueNode*>(argument->index);
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SET", "", tmp->value, curr_proc));
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADDI", "", it->num, curr_proc));
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUBI", "", it->num - 1, curr_proc));
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", 1, curr_proc));
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "GET", "", 0, curr_proc));
                code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STOREI", "", 1, curr_proc));
            }
            //not share + var
            else if(it->share == false && argument->index->type() == "IdentifierNode"){
                const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(argument->index);
                std::vector<ArrayRow>::iterator it_tmp = findInArrayRow(*(tmp->name), curr_proc, memory_array);
                if(it_tmp->share == false){
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOAD", "", it->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADD", "", it_tmp->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUB", "", it->num - 1, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", 1, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "GET", "", 0, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STOREI", "", 1, curr_proc));
                }
                else{
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOAD", "", it->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADDI", "", it_tmp->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUB", "", it->num - 1, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", 1, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "GET", "", 0, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STOREI", "", 1, curr_proc));
                }
            }
            //share + var
            else if(it->share == true && argument->index->type() == "IdentifierNode"){
                const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(argument->index);
                std::vector<ArrayRow>::iterator it_tmp = findInArrayRow(*(tmp->name), curr_proc, memory_array);
                if(it_tmp->share == false){
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", it->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADD", "", it_tmp->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUBI", "", it->num - 1, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", 1, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "GET", "", 0, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STOREI", "", 1, curr_proc));
                }
                else{
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "LOADI", "", it->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "ADDI", "", it_tmp->num, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "SUBI", "", it->num - 1, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STORE", "", 1, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "GET", "", 0, curr_proc));
                    code_intermediate.push_back(CodeIntermediateRow(code_intermediate[code_intermediate.size() - 1].num + 1, "", "STOREI", "", 1, curr_proc));
                }
            }
        }
    }
    else if(curr_type == "CommandsNode"){
        std::cout << "#" << curr_type << std::endl;
        const CommandsNode* ptr = dynamic_cast<const CommandsNode*>(curr);
        if(!ptr->body.empty()){
            for(int i = 0; i < ptr->body.size(); i++){
                recursiveIntermediateCodeGenerator(ptr->body[i], memory_array, curr_proc);
            }
        }
    }
    else if(curr_type == "DeclarationNode"){
        std::cout << "#" << curr_type << std::endl;
        const DeclarationNode* ptr = dynamic_cast<const DeclarationNode*>(curr);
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

void CodeGenerator::runIntermediateCodeGenerator(ProgramNode * root, MemoryArray * memory_array) {
    recursiveIntermediateCodeGenerator(root, memory_array, "");
    printIntermediateCode();
    transformIntermediateToFinal();
    printFinalCode();
    memory_array->printMemoryArray();
}