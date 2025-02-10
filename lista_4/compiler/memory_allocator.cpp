#include "memory_allocator.hpp"
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>
#include <limits>


VariableRow::VariableRow(std::string name, bool isArray, bool isIterator, long long begin, long long end, bool hasValue)
    : name(name), isArray(isArray), isIterator(isIterator), begin(begin), end(end), hasValue(hasValue) {
        if(isArray) this->hasValue = true;
    }

void VariableRow::printVariableRow() {
    std::cout << "name: " << name << "; array: " << isArray << "; iterator: " << isIterator << "; begin: " << begin << "; end: " << end << "; value: " << hasValue << "; firstIN: " << firstIn << "; firstOUT: " << firstOut;
}

ProcCallRow::ProcCallRow(std::string name, bool array)
    : varName(name), isArray(array) {}

void ProcCallRow::printProcCallRow() {
    std::cout << "name: " << varName << "; array: " << isArray;
}

bool Memory::checkDuplicates() {
    std::unordered_set<std::string> uniqueNames;
    for (const auto& name : names) {
        if (!uniqueNames.insert(name).second) {
            return true;
        }
    }
    for(const auto& vec : stacks){
        std::unordered_set<std::string> uniqueStacks;
        for (const auto& row : vec) {
            if (!uniqueStacks.insert(row.name).second) {
                return true;
            }
        }
    }
    return false;
}

void Memory::printMemory() {
    std::cout << "\x1b[33mMemory:\x1b[0m" << std::endl;
    if(!names.empty()){
        std::cout << "  Procedures:" << std::endl;
        for(std::string name : names){
            std::cout << "    " << name << std::endl;
        }
        std::cout << "  Memory:" << std::endl;
        for(long long i = 0; i < stacks.size(); i++){
            std::cout << "    " << names[i] << " all variables:" << std::endl;
            for(long long j = 0; j < stacks[i].size(); j++){
                std::cout << "      ";
                stacks[i][j].printVariableRow();
                std::cout << std::endl;
            }
        }
        for(long long i = 0; i < calls.size(); i++){
            std::cout << "    " << names[i] << " arguments:" << std::endl;
            for(long long j = 0; j < calls[i].size(); j++){
                std::cout << "      ";
                calls[i][j].printProcCallRow();
                std::cout << std::endl;
            }
        }
    }
    else{
        std::cout << "No procedures in memory." << std::endl;
    }
    std::cout << std::endl;
}

std::vector<VariableRow>::iterator Memory::findInStacks(std::string name) {
    auto it = std::find_if(this->stacks[this->stacks.size() - 1].begin(), this->stacks[this->stacks.size() - 1].end(), [&name](const VariableRow& row) {
            return row.name == name;
        });
}

std::vector<std::string>::iterator Memory::findInNames(std::string name) {
    auto it = std::find_if(this->names.begin(), this->names.end(), [&name](const std::string& row) {
            return row == name;
        });
}
