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
    std::cout << "\x1b[33mIntermediate Code:\x1b[0m" << std::endl;
    for(const auto& row : code){
        std::cout << "num: " << row.num << "; ";
        std::cout << "proc: " << row.proc << "; ";
        std::cout << "instruction: " << row.instruction << "; ";
        std::cout << "argument: " << row.argument << ";" << std::endl;
    }
    std::cout << std::endl;
}

void CodeGenerator::printFinalCode() {
    long long counter = 0;
    std::cout << "\x1b[33mFinal Code:\x1b[0m" << std::endl;
    for(const auto& row : code_final){
        std::cout << counter << ": " << row.instruction << " ";
        if(row.instruction != "HALF" && row.instruction != "HALT"){
            std::cout << row.argument;
        }
        std::cout << std::endl;
        counter++;
    }
    std::cout << std::endl;
}

long long CodeGenerator::setIterator() {
    current_instruction++;
    return current_instruction - 1;
}

void CodeGenerator::transformToFinal() {
    std::cout << "\x1b[34mFinale Code Generator is running...\x1b[0m" << std::endl;
    for(const auto& row : code){
        if(row.proc == "init" && row.instruction == "JUMP"){
            code_final.push_back(CodeFinalRow(row.instruction, findFirstWithLabel("main") - row.num));
        }
        else{
            code_final.push_back(CodeFinalRow(row.instruction, row.argument));
        }
    }
    std::cout << "\x1b[32mFinale Code Generator completed.\x1b[0m" << std::endl << std::endl;
}

void CodeGenerator::addMathOperations() {
    //MULT
    //dopasowanie znakow
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "MULT", "JNEG", 2));
    code.push_back(CodeRow(setIterator(), "MULT", "JUMP", 7));
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "MULT", "SUB", 2));
    code.push_back(CodeRow(setIterator(), "MULT", "STORE", 2));
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "MULT", "SUB", 3));
    code.push_back(CodeRow(setIterator(), "MULT", "STORE", 3));
    //czyszczenie rejestrów
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "MULT", "STORE", 4));
    code.push_back(CodeRow(setIterator(), "MULT", "STORE", 5));
    //mnożenie 
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "MULT", "JZERO", 16));
    code.push_back(CodeRow(setIterator(), "MULT", "HALF", NULL));
    code.push_back(CodeRow(setIterator(), "MULT", "STORE", 4));
    code.push_back(CodeRow(setIterator(), "MULT", "ADD", 4));
    code.push_back(CodeRow(setIterator(), "MULT", "SUB", 2));
    code.push_back(CodeRow(setIterator(), "MULT", "JZERO", 4));
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 5));
    code.push_back(CodeRow(setIterator(), "MULT", "ADD", 3));
    code.push_back(CodeRow(setIterator(), "MULT", "STORE", 5));
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "MULT", "HALF", NULL));
    code.push_back(CodeRow(setIterator(), "MULT", "STORE", 2));
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 3));
    code.push_back(CodeRow(setIterator(), "MULT", "ADD", 3));
    code.push_back(CodeRow(setIterator(), "MULT", "STORE", 3));
    code.push_back(CodeRow(setIterator(), "MULT", "JUMP", -16));
    code.push_back(CodeRow(setIterator(), "MULT", "LOAD", 5));
    code.push_back(CodeRow(setIterator(), "MULT", "RTRN", 10));

    //DIV
    //czyszczenie rejestrów
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 4));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 5));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 6));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 7));
    //sprawdzanie czy zero
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "JZERO", 50));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 3));
    code.push_back(CodeRow(setIterator(), "DIV", "JZERO", 48));
    //sprawdzanie znakow
    code.push_back(CodeRow(setIterator(), "DIV", "JPOS", 7));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 3));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 3));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 8));
    code.push_back(CodeRow(setIterator(), "DIV", "ADD", 7));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 7));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "JPOS", 7));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 8));
    code.push_back(CodeRow(setIterator(), "DIV", "ADD", 7));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 7));
    //dzielenie
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 3));
    code.push_back(CodeRow(setIterator(), "DIV", "JNEG", 23));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 3));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 5));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 8));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 6));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 5));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 5));
    code.push_back(CodeRow(setIterator(), "DIV", "JNEG", 8));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 5));
    code.push_back(CodeRow(setIterator(), "DIV", "ADD", 5));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 5));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 6));
    code.push_back(CodeRow(setIterator(), "DIV", "ADD", 6));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 6));
    code.push_back(CodeRow(setIterator(), "DIV", "JUMP", -10));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 5));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 4));
    code.push_back(CodeRow(setIterator(), "DIV", "ADD", 6));
    code.push_back(CodeRow(setIterator(), "DIV", "STORE", 4));
    code.push_back(CodeRow(setIterator(), "DIV", "JUMP", -24));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 7));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 8));
    code.push_back(CodeRow(setIterator(), "DIV", "JZERO", 2));
    code.push_back(CodeRow(setIterator(), "DIV", "JUMP", 4));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 4));
    code.push_back(CodeRow(setIterator(), "DIV", "RTRN", 11));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 4));
    code.push_back(CodeRow(setIterator(), "DIV", "RTRN", 11));

    //MOD
    //czyszczenie rejestrów
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 4));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 7));
    //sprawdzanie czy zero
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "MOD", "JZERO", 33));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 3));
    code.push_back(CodeRow(setIterator(), "MOD", "JZERO", 31));
    //sprawdzanie znakow
    code.push_back(CodeRow(setIterator(), "MOD", "JPOS", 6));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "MOD", "SUB", 3));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 3));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 8));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 7));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "MOD", "JPOS", 4));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "MOD", "SUB", 2));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 2));
    //modulo
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 2));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 4));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 4));
    code.push_back(CodeRow(setIterator(), "MOD", "SUB", 3));
    code.push_back(CodeRow(setIterator(), "MOD", "JNEG", 15));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 3));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 4));
    code.push_back(CodeRow(setIterator(), "MOD", "SUB", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "SUB", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "JNEG", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "ADD", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "JUMP", -7));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 4));
    code.push_back(CodeRow(setIterator(), "MOD", "SUB", 5));
    code.push_back(CodeRow(setIterator(), "MOD", "STORE", 4));
    code.push_back(CodeRow(setIterator(), "MOD", "JUMP", -16));
    code.push_back(CodeRow(setIterator(), "MOD", "LOAD", 7));
    code.push_back(CodeRow(setIterator(), "DIV", "JPOS", 3));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 4));
    code.push_back(CodeRow(setIterator(), "DIV", "RTRN", 12));
    code.push_back(CodeRow(setIterator(), "DIV", "LOAD", 9));
    code.push_back(CodeRow(setIterator(), "DIV", "SUB", 4));
    code.push_back(CodeRow(setIterator(), "DIV", "RTRN", 12));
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
    for(const auto& row : memory_array->memory_array){
        if(proc == row.proc && row.name != "BEGIN" && row.name != "ADRES" && row.name != "RTRN"){
            index++;
        }
        if(index == n + 1){
            return row.num;
        }
    }
    return 0;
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

void CodeGenerator::mathOperation(long long left, long long right, std::string operand , std::string curr_proc) {
    if(operand == "+"){
        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", left));
        code.push_back(CodeRow(setIterator(), curr_proc, "ADD", right));
    }
    else if(operand == "-"){
        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", left));
        code.push_back(CodeRow(setIterator(), curr_proc, "SUB", right));
    }
    else if(operand == "*"){
        long long jump = findFirstWithLabel("MULT");
        code.push_back(CodeRow(setIterator(), curr_proc, "SET", current_instruction + 3));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 10));
        code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump - current_instruction));
    }
    else if(operand == "/"){
        long long jump = findFirstWithLabel("DIV");
        code.push_back(CodeRow(setIterator(), curr_proc, "SET", current_instruction + 3));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 11));
        code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump - current_instruction));
    }
    else if(operand == "%"){
        long long jump = findFirstWithLabel("MOD");
        code.push_back(CodeRow(setIterator(), curr_proc, "SET", current_instruction + 3));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 12));
        code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump - current_instruction));
    }
}

//index - adress store, store - przechowuje value
void CodeGenerator::setRegisterForValue(long long index, long long value, std::string curr_proc) {
    code.push_back(CodeRow(setIterator(), curr_proc, "SET", value));
    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
}

void CodeGenerator::setRegisterValue(std::vector<ArrayRow>::iterator it, const IdentifierNode* ptr, long long index, std::string curr_proc, MemoryArray* memory_array) {
    if(it->isArray == false){
        if(it->isShare == false){
            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it->num));
            code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
        }
        else{
            code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it->num));
            code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
        }
    }
    else{
        if(ptr->index->type() == "ValueNode"){
            const ValueNode* index_ptr = dynamic_cast<const ValueNode*>(ptr->index);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", index_ptr->value));
                code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", index));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", index_ptr->value));
                code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", index));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
            }
        }
        else{
            const IdentifierNode* index_ptr = dynamic_cast<const IdentifierNode*>(ptr->index);
            std::vector<ArrayRow>::iterator it_index = findInArrayRow(*(index_ptr->name), curr_proc, memory_array);
            if(it->isShare == false){
                if(it_index->isShare == false){
                    //tab: local
                    //index: local
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_index->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", index));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index)); //ZMIANY
                }
                else{
                    //tab: local
                    //index: shared
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it_index->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", index));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                }
            }
            else{
                if(it_index->isShare == false){
                    //tab: shared
                    //index: local
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_index->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", index));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                }
                else{
                    //tab: shared
                    //index: shared
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it_index->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", index));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                }
            }
        }
    }
}

void CodeGenerator::setRegisterAdress(std::vector<ArrayRow>::iterator it, const IdentifierNode* ptr, long long index, std::string curr_proc, MemoryArray* memory_array) {
    if(it->isArray == false){
        if(it->isShare == false){
            code.push_back(CodeRow(setIterator(), curr_proc, "SET", it->num));
            code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
        }
        else{
            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it->num));
            code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
        }
    }
    else{
        if(ptr->index->type() == "ValueNode"){
            const ValueNode* index_ptr = dynamic_cast<const ValueNode*>(ptr->index);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", index_ptr->value));
                code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", index_ptr->value));
                code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
            }
        }
        else{
            const IdentifierNode* index_ptr = dynamic_cast<const IdentifierNode*>(ptr->index);
            std::vector<ArrayRow>::iterator it_index = findInArrayRow(*(index_ptr->name), curr_proc, memory_array);
            if(it->isShare == false){
                if(it_index->isShare == false){
                    //tab: local
                    //index: local
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_index->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                }
                else{
                    //tab: local
                    //index: shared
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it_index->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUB", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADD", it->num - 2));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                }
            }
            else{
                if(it_index->isShare == false){
                    //tab: shared
                    //index: local
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", it_index->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                }
                else{
                    //tab: shared
                    //index: shared
                    code.push_back(CodeRow(setIterator(), curr_proc, "LOADI", it_index->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "SUBI", it->num - 1));
                    code.push_back(CodeRow(setIterator(), curr_proc, "ADDI", it->num));
                    code.push_back(CodeRow(setIterator(), curr_proc, "STORE", index));
                }
            }
        }
    }
}

CodeRow::CodeRow(long long num, std::string proc, std::string instruction, long long argument)
    : num(num), proc(proc), instruction(instruction), argument(argument) {}

CodeFinalRow::CodeFinalRow(std::string instruction, long long argument)
    : instruction(instruction), argument(argument) {}



void CodeGenerator::recursiveCodeGenerator(NodeAST * curr, MemoryArray * memory_array, std::string curr_proc) {

    std::string curr_type = curr->type();
    
    if(curr_type == "ProgramNode"){
        
        const ProgramNode* ptr = dynamic_cast<const ProgramNode*>(curr);
        //Ustawienie zera na potrzeby zerowania akumulatora LOAD < SET
        code.push_back(CodeRow(setIterator(), "init", "SET", 1));
        code.push_back(CodeRow(setIterator(), "init", "STORE", 8));
        code.push_back(CodeRow(setIterator(), "init", "SET", 0));
        code.push_back(CodeRow(setIterator(), "init", "STORE", 9));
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
        addMathOperations();
        if(ptr->procedures != nullptr){
            recursiveCodeGenerator(ptr->procedures, memory_array, curr_proc);
        }
        recursiveCodeGenerator(ptr->mainBlock, memory_array, "main");
    }
    else if(curr_type == "ProceduresNode"){
        
        const ProceduresNode* ptr = dynamic_cast<const ProceduresNode*>(curr);
        if(!ptr->procedures.empty()){
            for (ProcedureNode* procedure : ptr->procedures) {
                recursiveCodeGenerator(procedure, memory_array, curr_proc);
            }
        }
    }
    else if(curr_type == "ProcedureNode"){
        
        const ProcedureNode* ptr = dynamic_cast<const ProcedureNode*>(curr);
        recursiveCodeGenerator(ptr->commands, memory_array, *(ptr->arguments->name));
        std::vector<ArrayRow>::iterator it = findInArrayRow("RTRN", *(ptr->arguments->name), memory_array);
        code.push_back(CodeRow(setIterator(), *(ptr->arguments->name), "RTRN", it->num));
    }
    else if(curr_type == "ProcedureHeadNode"){
        
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "ArgumentsNode"){
        
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "ArgumentNode"){
        
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
}
    else if(curr_type == "MainNode"){
        
        const MainNode* ptr = dynamic_cast<const MainNode*>(curr);
        recursiveCodeGenerator(ptr->body, memory_array, curr_proc);
        code.push_back(CodeRow(setIterator(), curr_proc, "HALT", NULL));
    }
    else if(curr_type == "DeclarationsNode"){
        
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "AssignmentNode"){
        
        const AssignmentNode* ptr = dynamic_cast<const AssignmentNode*>(curr);
        const IdentifierNode* base_ptr = dynamic_cast<const IdentifierNode*>(ptr->identifier);
        std::vector<ArrayRow>::iterator base_it = findInArrayRow(*(base_ptr->name), curr_proc, memory_array);
        if(ptr->expression->type() == "ValueNode"){
            const ValueNode* expr_ptr = dynamic_cast<const ValueNode*>(ptr->expression);
            setRegisterAdress(base_it, base_ptr, 1, curr_proc, memory_array);
            code.push_back(CodeRow(setIterator(), curr_proc, "SET", expr_ptr->value));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        else if(ptr->expression->type() == "IdentifierNode"){
            const IdentifierNode* expr_ptr = dynamic_cast<const IdentifierNode*>(ptr->expression);
            std::vector<ArrayRow>::iterator expr_it = findInArrayRow(*(expr_ptr->name), curr_proc, memory_array);
            setRegisterAdress(base_it, base_ptr, 1, curr_proc, memory_array);
            setRegisterValue(expr_it, expr_ptr, 2, curr_proc, memory_array);
            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", 2));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        else{ //binary_expression
            const BinaryExpressionNode* expr_ptr = dynamic_cast<const BinaryExpressionNode*>(ptr->expression);
            if(expr_ptr->leftOperand->type() == "IdentifierNode" && expr_ptr->rightOperand->type() == "IdentifierNode"){
                const IdentifierNode* left_ptr = dynamic_cast<const IdentifierNode*>(expr_ptr->leftOperand);
                std::vector<ArrayRow>::iterator left_it = findInArrayRow(*(left_ptr->name), curr_proc, memory_array);
                const IdentifierNode* right_ptr = dynamic_cast<const IdentifierNode*>(expr_ptr->rightOperand);
                std::vector<ArrayRow>::iterator right_it = findInArrayRow(*(right_ptr->name), curr_proc, memory_array);
                setRegisterAdress(base_it, base_ptr, 1, curr_proc, memory_array);
                setRegisterValue(left_it, left_ptr, 2, curr_proc, memory_array);
                setRegisterValue(right_it, right_ptr, 3, curr_proc, memory_array);
                mathOperation(2, 3, expr_ptr->opr, curr_proc);
                code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
            }
            else if(expr_ptr->leftOperand->type() == "ValueNode" && expr_ptr->rightOperand->type() == "IdentifierNode"){
                const ValueNode* left_ptr = dynamic_cast<const ValueNode*>(expr_ptr->leftOperand);
                const IdentifierNode* right_ptr = dynamic_cast<const IdentifierNode*>(expr_ptr->rightOperand);
                std::vector<ArrayRow>::iterator right_it = findInArrayRow(*(right_ptr->name), curr_proc, memory_array);
                setRegisterAdress(base_it, base_ptr, 1, curr_proc, memory_array);
                setRegisterForValue(2, left_ptr->value, curr_proc);
                setRegisterValue(right_it, right_ptr, 3, curr_proc, memory_array);
                mathOperation(2, 3, expr_ptr->opr, curr_proc);
                code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
            }
            else if(expr_ptr->leftOperand->type() == "IdentifierNode" && expr_ptr->rightOperand->type() == "ValueNode"){
                const IdentifierNode* left_ptr = dynamic_cast<const IdentifierNode*>(expr_ptr->leftOperand);
                std::vector<ArrayRow>::iterator left_it = findInArrayRow(*(left_ptr->name), curr_proc, memory_array);
                const ValueNode* right_ptr = dynamic_cast<const ValueNode*>(expr_ptr->rightOperand);
                setRegisterAdress(base_it, base_ptr, 1, curr_proc, memory_array);
                setRegisterValue(left_it, left_ptr, 2, curr_proc, memory_array);
                setRegisterForValue(3, right_ptr->value, curr_proc);
                mathOperation(2, 3, expr_ptr->opr, curr_proc);
                code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
            }
            else{
                const ValueNode* left_ptr = dynamic_cast<const ValueNode*>(expr_ptr->leftOperand);
                const ValueNode* right_ptr = dynamic_cast<const ValueNode*>(expr_ptr->rightOperand);
                setRegisterAdress(base_it, base_ptr, 1, curr_proc, memory_array);
                setRegisterForValue(2, left_ptr->value, curr_proc);
                setRegisterForValue(3, right_ptr->value, curr_proc);
                mathOperation(2, 3, expr_ptr->opr, curr_proc);
                code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
            }
        }
    }
    else if(curr_type == "IfNode"){
        
        const IfNode* ptr = dynamic_cast<const IfNode*>(curr);
        const ConditionNode* cond = dynamic_cast<const ConditionNode*>(ptr->condition);
        long long out_jump_num;
        long long after_then_jump;
        // Ładujemy do akumulatora wynik
        if(cond->leftOperand->type() == "IdentifierNode" && cond->rightOperand->type() == "IdentifierNode"){
            const IdentifierNode* left_ptr = dynamic_cast<const IdentifierNode*>(cond->leftOperand);
            std::vector<ArrayRow>::iterator left_it = findInArrayRow(*(left_ptr->name), curr_proc, memory_array);
            const IdentifierNode* right_ptr = dynamic_cast<const IdentifierNode*>(cond->rightOperand);
            std::vector<ArrayRow>::iterator right_it = findInArrayRow(*(right_ptr->name), curr_proc, memory_array);
            setRegisterValue(left_it, left_ptr, 2, curr_proc, memory_array);
            setRegisterValue(right_it, right_ptr, 3, curr_proc, memory_array);
            mathOperation(2, 3, "-", curr_proc);
        }
        else if(cond->leftOperand->type() == "ValueNode" && cond->rightOperand->type() == "IdentifierNode"){
            const ValueNode* left_ptr = dynamic_cast<const ValueNode*>(cond->leftOperand);
            const IdentifierNode* right_ptr = dynamic_cast<const IdentifierNode*>(cond->rightOperand);
            std::vector<ArrayRow>::iterator right_it = findInArrayRow(*(right_ptr->name), curr_proc, memory_array);
            setRegisterForValue(2, left_ptr->value, curr_proc);
            setRegisterValue(right_it, right_ptr, 3, curr_proc, memory_array);
            mathOperation(2, 3, "-", curr_proc);
        }
        else if(cond->leftOperand->type() == "IdentifierNode" && cond->rightOperand->type() == "ValueNode"){
            const IdentifierNode* left_ptr = dynamic_cast<const IdentifierNode*>(cond->leftOperand);
            std::vector<ArrayRow>::iterator left_it = findInArrayRow(*(left_ptr->name), curr_proc, memory_array);
            const ValueNode* right_ptr = dynamic_cast<const ValueNode*>(cond->rightOperand);
            setRegisterValue(left_it, left_ptr, 2, curr_proc, memory_array);
            setRegisterForValue(3, right_ptr->value, curr_proc);
            mathOperation(2, 3, "-", curr_proc);
        }
        else{
            const ValueNode* left_ptr = dynamic_cast<const ValueNode*>(cond->leftOperand);
            const ValueNode* right_ptr = dynamic_cast<const ValueNode*>(cond->rightOperand);
            setRegisterForValue(2, left_ptr->value, curr_proc);
            setRegisterForValue(3, right_ptr->value, curr_proc);
            mathOperation(2, 3, "-", curr_proc);
        }
        // Sprawdzamy skoki
        if(cond->opr == ">"){
            code.push_back(CodeRow(setIterator(), curr_proc, "JPOS", 2));
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", 0));
        }
        else if(cond->opr == "<"){
            code.push_back(CodeRow(setIterator(), curr_proc, "JNEG", 2));
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", 0));
        }
        else if(cond->opr == "="){
            code.push_back(CodeRow(setIterator(), curr_proc, "JZERO", 2));
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", 0));
        }
        else if(cond->opr == ">="){
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JNEG", 0));
        }
        else if(cond->opr == "<="){
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JPOS", 0));
        }
        else if(cond->opr == "!="){
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JZERO", 0));
        }
        recursiveCodeGenerator(ptr->thenCommands, memory_array, curr_proc);
        if(ptr->elseCommands == nullptr){
            code[out_jump_num].argument = current_instruction - out_jump_num;
        }
        else{
            after_then_jump = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", 0));
            code[out_jump_num].argument = current_instruction - out_jump_num;
            recursiveCodeGenerator(ptr->elseCommands, memory_array, curr_proc);
            code[after_then_jump].argument = current_instruction - after_then_jump;
        }
    }
    else if(curr_type == "WhileNode"){
        
        const WhileNode* ptr = dynamic_cast<const WhileNode*>(curr);
        long long jump_back = current_instruction;
        long long out_jump_num; //index gdzie trzeba dodać skok poza pętlę
        const ConditionNode* cond = dynamic_cast<const ConditionNode*>(ptr->condition);
        // Ładujemy do akumulatora wynik
        if(cond->leftOperand->type() == "IdentifierNode" && cond->rightOperand->type() == "IdentifierNode"){
            const IdentifierNode* left_ptr = dynamic_cast<const IdentifierNode*>(cond->leftOperand);
            std::vector<ArrayRow>::iterator left_it = findInArrayRow(*(left_ptr->name), curr_proc, memory_array);
            const IdentifierNode* right_ptr = dynamic_cast<const IdentifierNode*>(cond->rightOperand);
            std::vector<ArrayRow>::iterator right_it = findInArrayRow(*(right_ptr->name), curr_proc, memory_array);
            setRegisterValue(left_it, left_ptr, 2, curr_proc, memory_array);
            setRegisterValue(right_it, right_ptr, 3, curr_proc, memory_array);
            mathOperation(2, 3, "-", curr_proc);
        }
        else if(cond->leftOperand->type() == "ValueNode" && cond->rightOperand->type() == "IdentifierNode"){
            const ValueNode* left_ptr = dynamic_cast<const ValueNode*>(cond->leftOperand);
            const IdentifierNode* right_ptr = dynamic_cast<const IdentifierNode*>(cond->rightOperand);
            std::vector<ArrayRow>::iterator right_it = findInArrayRow(*(right_ptr->name), curr_proc, memory_array);
            setRegisterForValue(2, left_ptr->value, curr_proc);
            setRegisterValue(right_it, right_ptr, 3, curr_proc, memory_array);
            mathOperation(2, 3, "-", curr_proc);
        }
        else if(cond->leftOperand->type() == "IdentifierNode" && cond->rightOperand->type() == "ValueNode"){
            const IdentifierNode* left_ptr = dynamic_cast<const IdentifierNode*>(cond->leftOperand);
            std::vector<ArrayRow>::iterator left_it = findInArrayRow(*(left_ptr->name), curr_proc, memory_array);
            const ValueNode* right_ptr = dynamic_cast<const ValueNode*>(cond->rightOperand);
            setRegisterValue(left_it, left_ptr, 2, curr_proc, memory_array);
            setRegisterForValue(3, right_ptr->value, curr_proc);
            mathOperation(2, 3, "-", curr_proc);
        }
        else{
            const ValueNode* left_ptr = dynamic_cast<const ValueNode*>(cond->leftOperand);
            const ValueNode* right_ptr = dynamic_cast<const ValueNode*>(cond->rightOperand);
            setRegisterForValue(2, left_ptr->value, curr_proc);
            setRegisterForValue(3, right_ptr->value, curr_proc);
            mathOperation(2, 3, "-", curr_proc);
        }
        // Sprawdzamy skoki
        if(cond->opr == ">"){
            code.push_back(CodeRow(setIterator(), curr_proc, "JPOS", 2));
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", 0));
        }
        else if(cond->opr == "<"){
            code.push_back(CodeRow(setIterator(), curr_proc, "JNEG", 2));
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", 0));
        }
        else if(cond->opr == "="){
            code.push_back(CodeRow(setIterator(), curr_proc, "JZERO", 2));
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", 0));
        }
        else if(cond->opr == ">="){
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JNEG", 0));
        }
        else if(cond->opr == "<="){
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JPOS", 0));
        }
        else if(cond->opr == "!="){
            out_jump_num = current_instruction;
            code.push_back(CodeRow(setIterator(), curr_proc, "JZERO", 0));
        }
        //tuaj  wykonaj ciało pętli:
        recursiveCodeGenerator(ptr->commands, memory_array, curr_proc);
        code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump_back - current_instruction));
        code[out_jump_num].argument = current_instruction - out_jump_num;
    }
    else if(curr_type == "ForDownNode"){
        const ForDownNode* ptr = dynamic_cast<const ForDownNode*>(curr);
        bool is_iterator_shared;
        long long iterator_adress;
        long long condition_adress;
        std::vector<ArrayRow>::iterator tmp_it = findInArrayRow(*(ptr->iterator), curr_proc, memory_array);
        //ustalenie adresu iteratora
        if(tmp_it != memory_array->memory_array.end()){
            is_iterator_shared = false;
            iterator_adress = tmp_it->num;
        }
        else{
            is_iterator_shared = true;
            long long last = memory_array->memory_array[memory_array->memory_array.size() - 1].num;
            memory_array->memory_array.push_back(ArrayRow(last + 1, *(ptr->iterator), curr_proc, false, false, false, 0));
            iterator_adress = last + 1;
        }
        std::vector<ArrayRow>::iterator it = findInArrayRow(*(ptr->iterator), curr_proc, memory_array);
        //tworzymy zmienna dla warunku stopu petli
        long long last = memory_array->memory_array[memory_array->memory_array.size() - 1].num;
        memory_array->memory_array.push_back(ArrayRow(last + 1, *(ptr->iterator) + "COND", curr_proc, false, false, false, 0));
        condition_adress = last + 1;
        //ustawienie iteratora na wartość "from"
        if(ptr->from->type() == "ValueNode"){
            const ValueNode* expr_ptr = dynamic_cast<const ValueNode*>(ptr->from);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", iterator_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", iterator_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            code.push_back(CodeRow(setIterator(), curr_proc, "SET", expr_ptr->value));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        else if(ptr->from->type() == "IdentifierNode"){
            const IdentifierNode* expr_ptr = dynamic_cast<const IdentifierNode*>(ptr->from);
            std::vector<ArrayRow>::iterator expr_it = findInArrayRow(*(expr_ptr->name), curr_proc, memory_array);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", iterator_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", iterator_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            setRegisterValue(expr_it, expr_ptr, 2, curr_proc, memory_array);
            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", 2));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        //ustawienie condition na to/downto
        if(ptr->to->type() == "ValueNode"){
            const ValueNode* expr_ptr = dynamic_cast<const ValueNode*>(ptr->to);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", condition_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", condition_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            code.push_back(CodeRow(setIterator(), curr_proc, "SET", expr_ptr->value));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        else if(ptr->to->type() == "IdentifierNode"){
            const IdentifierNode* expr_ptr = dynamic_cast<const IdentifierNode*>(ptr->to);
            std::vector<ArrayRow>::iterator expr_it = findInArrayRow(*(expr_ptr->name), curr_proc, memory_array);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", condition_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", condition_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            setRegisterValue(expr_it, expr_ptr, 2, curr_proc, memory_array);
            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", 2));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        //sprawdzamy warunek pętli
        long long jump_to_cond = current_instruction;
        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", iterator_adress));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 2));
        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", condition_adress));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 3));
        mathOperation(2, 3, "-", curr_proc);
        long long out_jump_num = current_instruction;
        code.push_back(CodeRow(setIterator(), curr_proc, "JNEG", 0));
        //wykonaj komendy w pętli
        recursiveCodeGenerator(ptr->commands, memory_array, curr_proc);
        //dodaj -1 do iteratora
        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", iterator_adress));
        code.push_back(CodeRow(setIterator(), curr_proc, "SUB", 8));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", iterator_adress));
        code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump_to_cond - current_instruction));
        code[out_jump_num].argument = current_instruction - out_jump_num;
        memory_array->memory_array.pop_back();
        if(is_iterator_shared){
            memory_array->memory_array.pop_back();
        }
    }
    else if(curr_type == "ForUpNode"){
        const ForUpNode* ptr = dynamic_cast<const ForUpNode*>(curr);
        bool is_iterator_shared;
        long long iterator_adress;
        long long condition_adress;
        std::vector<ArrayRow>::iterator tmp_it = findInArrayRow(*(ptr->iterator), curr_proc, memory_array);
        //ustalenie adresu iteratora
        if(tmp_it != memory_array->memory_array.end()){
            is_iterator_shared = false;
            iterator_adress = tmp_it->num;
        }
        else{
            is_iterator_shared = true;
            long long last = memory_array->memory_array[memory_array->memory_array.size() - 1].num;
            memory_array->memory_array.push_back(ArrayRow(last + 1, *(ptr->iterator), curr_proc, false, false, false, 0));
            iterator_adress = last + 1;
        }
        std::vector<ArrayRow>::iterator it = findInArrayRow(*(ptr->iterator), curr_proc, memory_array);
        //tworzymy zmienna dla warunku stopu petli
        long long last = memory_array->memory_array[memory_array->memory_array.size() - 1].num;
        memory_array->memory_array.push_back(ArrayRow(last + 1, *(ptr->iterator) + "COND", curr_proc, false, false, false, 0));
        condition_adress = last + 1;
        //ustawienie iteratora na wartość "from"
        if(ptr->from->type() == "ValueNode"){
            const ValueNode* expr_ptr = dynamic_cast<const ValueNode*>(ptr->from);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", iterator_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", iterator_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            code.push_back(CodeRow(setIterator(), curr_proc, "SET", expr_ptr->value));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        else if(ptr->from->type() == "IdentifierNode"){
            const IdentifierNode* expr_ptr = dynamic_cast<const IdentifierNode*>(ptr->from);
            std::vector<ArrayRow>::iterator expr_it = findInArrayRow(*(expr_ptr->name), curr_proc, memory_array);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", iterator_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", iterator_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            setRegisterValue(expr_it, expr_ptr, 2, curr_proc, memory_array);
            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", 2));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        //ustawienie condition na to/downto
        if(ptr->to->type() == "ValueNode"){
            const ValueNode* expr_ptr = dynamic_cast<const ValueNode*>(ptr->to);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", condition_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", condition_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            code.push_back(CodeRow(setIterator(), curr_proc, "SET", expr_ptr->value));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        else if(ptr->to->type() == "IdentifierNode"){
            const IdentifierNode* expr_ptr = dynamic_cast<const IdentifierNode*>(ptr->to);
            std::vector<ArrayRow>::iterator expr_it = findInArrayRow(*(expr_ptr->name), curr_proc, memory_array);
            if(it->isShare == false){
                code.push_back(CodeRow(setIterator(), curr_proc, "SET", condition_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            else{
                code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", condition_adress));
                code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 1));
            }
            setRegisterValue(expr_it, expr_ptr, 2, curr_proc, memory_array);
            code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", 2));
            code.push_back(CodeRow(setIterator(), curr_proc, "STOREI", 1));
        }
        //sprawdzamy warunek pętli
        long long jump_to_cond = current_instruction;
        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", iterator_adress));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 2));
        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", condition_adress));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", 3));
        mathOperation(2, 3, "-", curr_proc);
        long long out_jump_num = current_instruction;
        code.push_back(CodeRow(setIterator(), curr_proc, "JPOS", 0));
        //wykonaj komendy w pętli
        recursiveCodeGenerator(ptr->commands, memory_array, curr_proc);
        //dodaj +1 do iteratora
        code.push_back(CodeRow(setIterator(), curr_proc, "LOAD", iterator_adress));
        code.push_back(CodeRow(setIterator(), curr_proc, "ADD", 8));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", iterator_adress));
        code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump_to_cond - current_instruction));
        code[out_jump_num].argument = current_instruction - out_jump_num;
        if(is_iterator_shared){
            memory_array->memory_array.pop_back();
        }
    }
    else if(curr_type == "RepeatUntilNode"){
        
        const RepeatUntilNode* ptr = dynamic_cast<const RepeatUntilNode*>(curr);
        long long jump_back = current_instruction;
        //tuaj  wykonaj ciało pętli:
        recursiveCodeGenerator(ptr->commands, memory_array, curr_proc);
        const ConditionNode* cond = dynamic_cast<const ConditionNode*>(ptr->condition);
        // Ładujemy do akumulatora wynik
        if(cond->leftOperand->type() == "IdentifierNode" && cond->rightOperand->type() == "IdentifierNode"){
            const IdentifierNode* left_ptr = dynamic_cast<const IdentifierNode*>(cond->leftOperand);
            std::vector<ArrayRow>::iterator left_it = findInArrayRow(*(left_ptr->name), curr_proc, memory_array);
            const IdentifierNode* right_ptr = dynamic_cast<const IdentifierNode*>(cond->rightOperand);
            std::vector<ArrayRow>::iterator right_it = findInArrayRow(*(right_ptr->name), curr_proc, memory_array);
            setRegisterValue(left_it, left_ptr, 2, curr_proc, memory_array);
            setRegisterValue(right_it, right_ptr, 3, curr_proc, memory_array);
            mathOperation(2, 3, "-", curr_proc);
        }
        else if(cond->leftOperand->type() == "ValueNode" && cond->rightOperand->type() == "IdentifierNode"){
            const ValueNode* left_ptr = dynamic_cast<const ValueNode*>(cond->leftOperand);
            const IdentifierNode* right_ptr = dynamic_cast<const IdentifierNode*>(cond->rightOperand);
            std::vector<ArrayRow>::iterator right_it = findInArrayRow(*(right_ptr->name), curr_proc, memory_array);
            setRegisterForValue(2, left_ptr->value, curr_proc);
            setRegisterValue(right_it, right_ptr, 3, curr_proc, memory_array);
            mathOperation(2, 3, "-", curr_proc);
        }
        else if(cond->leftOperand->type() == "IdentifierNode" && cond->rightOperand->type() == "ValueNode"){
            const IdentifierNode* left_ptr = dynamic_cast<const IdentifierNode*>(cond->leftOperand);
            std::vector<ArrayRow>::iterator left_it = findInArrayRow(*(left_ptr->name), curr_proc, memory_array);
            const ValueNode* right_ptr = dynamic_cast<const ValueNode*>(cond->rightOperand);
            setRegisterValue(left_it, left_ptr, 2, curr_proc, memory_array);
            setRegisterForValue(3, right_ptr->value, curr_proc);
            mathOperation(2, 3, "-", curr_proc);
        }
        else{
            const ValueNode* left_ptr = dynamic_cast<const ValueNode*>(cond->leftOperand);
            const ValueNode* right_ptr = dynamic_cast<const ValueNode*>(cond->rightOperand);
            setRegisterForValue(2, left_ptr->value, curr_proc);
            setRegisterForValue(3, right_ptr->value, curr_proc);
            mathOperation(2, 3, "-", curr_proc);
        }
        // Sprawdzamy skoki
        if(cond->opr == "<="){
            code.push_back(CodeRow(setIterator(), curr_proc, "JPOS", jump_back - current_instruction));
        }
        else if(cond->opr == ">="){
            code.push_back(CodeRow(setIterator(), curr_proc, "JNEG", jump_back - current_instruction));
        }
        else if(cond->opr == "!="){
            code.push_back(CodeRow(setIterator(), curr_proc, "JZERO", jump_back - current_instruction));
        }
        else if(cond->opr == "<"){
            code.push_back(CodeRow(setIterator(), curr_proc, "JNEG", 2));
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump_back - current_instruction));
        }
        else if(cond->opr == ">"){
            code.push_back(CodeRow(setIterator(), curr_proc, "JPOS", 2));
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump_back - current_instruction));
        }
        else if(cond->opr == "="){
            code.push_back(CodeRow(setIterator(), curr_proc, "JZERO", 2));
            code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", jump_back - current_instruction));
        }
    }
    else if(curr_type == "ProcedureCallNode"){
        
        const ProcedureCallNode* ptr = dynamic_cast<const ProcedureCallNode*>(curr);
        std::string call_name = *(ptr->procedureName);
        for(int i = 0; i < ptr->arguments->args.size(); i++){
            const IdentifierNode* tmp = dynamic_cast<const IdentifierNode*>(ptr->arguments->args[i]);
            std::vector<ArrayRow>::iterator it_call = findInArrayRow(*(tmp->name), curr_proc, memory_array);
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
        }
        code.push_back(CodeRow(setIterator(), curr_proc, "SET", current_instruction + 3));
        code.push_back(CodeRow(setIterator(), curr_proc, "STORE", findInArrayRow("RTRN", call_name, memory_array)->num));
        code.push_back(CodeRow(setIterator(), curr_proc, "JUMP", findFirstWithLabel(call_name) - current_instruction));
    }
    else if(curr_type == "ProcedureCallArguments"){
        
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "WriteNode"){
        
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
        
        const CommandsNode* ptr = dynamic_cast<const CommandsNode*>(curr);
        if(!ptr->body.empty()){
            for(int i = 0; i < ptr->body.size(); i++){
                recursiveCodeGenerator(ptr->body[i], memory_array, curr_proc);
            }
        }
    }
    else if(curr_type == "DeclarationNode"){
        
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "ConditionNode"){
        
        const ConditionNode* ptr = dynamic_cast<const ConditionNode*>(curr);
    }
    else if(curr_type == "BinaryExpressionNode"){
        
        const BinaryExpressionNode* ptr = dynamic_cast<const BinaryExpressionNode*>(curr);
    }
    else if(curr_type == "IdentifierNode"){
        
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else if(curr_type == "ValueNode"){
        
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
        //not used
    }
    else{
        std::cout << "\x1b[31mERROR:\x1b[0m Unknown node type." << std::endl;
    }
}

void CodeGenerator::runCodeGenerator(ProgramNode * root, MemoryArray * memory_array) {
    std::cout << "\x1b[34mIntermediate Code Generator is running...\x1b[0m" << std::endl;
    recursiveCodeGenerator(root, memory_array, "");
    std::cout << "\x1b[32mIntermediate Code Generator completed.\x1b[0m" << std::endl << std::endl;
}
