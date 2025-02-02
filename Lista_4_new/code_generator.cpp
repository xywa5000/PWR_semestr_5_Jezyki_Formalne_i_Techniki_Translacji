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
        std::cout << "ET_in: " << row.ET_in << "; ";
        std::cout << "instruction: " << row.instruction << "; ";
        std::cout << "argument: " << row.argument << ";";
        std::cout << "ET_out: " << row.ET_out << ";" << std::endl;
    }
}

std::vector<ArrayRow>::iterator CodeGenerator::findInIntermediate(std::string name, std::string proc, MemoryArray* memory_array) {
    auto it = std::find_if(memory_array->memory_array.begin(), memory_array->memory_array.end(), [&name, &proc](const ArrayRow& row) {
            return row.name == name && row.proc == proc;
        });
}

long long CodeGenerator::get_number_of(std::string name, std::string proc, MemoryArray* memory_array, IdentifierNode* argument) {
    std::vector<ArrayRow>::iterator it = findInIntermediate(*(argument->name), proc, memory_array);
    if(it->share == false){
        if(true){

        }
    }
    else{

    }
    
}

CodeIntermediateRow::CodeIntermediateRow(long long num, std::string ET_in, std::string instruction, std::string ET_out, long long argument)
    : num(num), ET_in(ET_in), instruction(instruction), ET_out(ET_out), argument(argument) {}

void CodeGenerator::recursiveIntermediateCodeGenerator(NodeAST * curr, MemoryArray * memory_array, std::string curr_proc) {
    std::string curr_type = curr->type();
    if(curr_type == "ProgramNode"){
        std::cout << "#" << curr_type << std::endl;
        const ProgramNode* ptr = dynamic_cast<const ProgramNode*>(curr);
        code_intermediate.push_back(CodeIntermediateRow(0, "", "JUMP", "main", NULL));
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
        code_intermediate.push_back(CodeIntermediateRow(0, *(ptr->arguments->name), "NONE", "", NULL));
        recursiveIntermediateCodeGenerator(ptr->commands, memory_array, *(ptr->arguments->name));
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
        code_intermediate.push_back(CodeIntermediateRow(0, "main", "NONE", "", NULL));
        recursiveIntermediateCodeGenerator(ptr->body, memory_array, curr_proc);
        code_intermediate.push_back(CodeIntermediateRow(0, "", "HALT", "", NULL));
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
    }
    else if(curr_type == "ProcedureCallArguments"){
        std::cout << "#" << curr_type << std::endl;
        //not used
    }
    else if(curr_type == "WriteNode"){
        std::cout << "#" << curr_type << std::endl;
        const WriteNode* ptr = dynamic_cast<const WriteNode*>(curr);
    }
    else if(curr_type == "ReadNode"){
        std::cout << "#" << curr_type << std::endl;
        const ReadNode* ptr = dynamic_cast<const ReadNode*>(curr);
        const IdentifierNode* argument = dynamic_cast<const IdentifierNode*>(ptr->identifier);
        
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
}