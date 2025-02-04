#include "memory_array.hpp"
#include "memory_allocator.hpp"
#include "semantic_analyser.hpp"
#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <algorithm>
#include <unordered_set>
#include <limits>

ArrayRow::ArrayRow(long long num, std::string name, std::string proc, bool isShare, bool isArray, bool hasValue, long long value)
    : num(num), name(name), proc(proc), isShare(isShare), isArray(isArray), hasValue(hasValue), value(value) {}


void MemoryArray::printMemoryArray() {
    std::cout << "\x1b[33mMemory Array:\x1b[0m" << std::endl;
    for(const auto& row : memory_array){
        std::cout << "num: " << row.num << "; ";
        std::cout << "proc: " << row.proc << "; ";
        std::cout << "name: " << row.name << "; ";
        std::cout << "isShare: " << row.isShare << "; ";
        std::cout << "isArray: " << row.isArray << "; ";
        std::cout << "isArray: " << row.isArray << "; ";
        std::cout << "hasValue: " << row.hasValue << "; ";
        std::cout << "value: " << row.value << "; ";
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

bool MemoryArray::isArgument(std::string name, long long index_procedure, Memory* memory) {
    for(const auto& var : memory->calls[index_procedure]){
        if(var.varName == name){
            return true;
        }
    }
    return false;
}

void MemoryArray::makeMemoryArray(Memory* memory) {
    std::cout << "\x1b[34mMemory Array Creator is running...\x1b[0m" << std::endl;
    long long iterator = 13;
    long long index_procedure = 0;
    memory_array.push_back(ArrayRow(10, "RTRN", "MULT", false, false, false, 0));
    memory_array.push_back(ArrayRow(11, "RTRN", "DIV", false, false, false, 0));
    memory_array.push_back(ArrayRow(12, "RTRN", "MOD", false, false, false, 0));
    for(const auto& procedure : memory->stacks){
        long long index_var = 0;
        for(const auto& var : procedure){
            bool isShare = isArgument(var.name, index_procedure, memory);
            if(var.isArray){
                if(!isShare){
                    memory_array.push_back(ArrayRow(iterator, "ADRES", memory->names[index_procedure], isShare, var.isArray, false, 0));
                    iterator++;
                }
                memory_array.push_back(ArrayRow(iterator, "BEGIN", memory->names[index_procedure], isShare, var.isArray, false, 0));
                iterator++;
            }
            memory_array.push_back(ArrayRow(iterator, var.name, memory->names[index_procedure], isShare, var.isArray, false, 0));
            iterator++;
            if(!isShare && var.isArray){
                //BEGIN
                memory_array[memory_array.size() - 2].hasValue = true;
                memory_array[memory_array.size() - 2].value = var.begin;
                //ADRES
                memory_array[memory_array.size() - 3].hasValue = true;
                memory_array[memory_array.size() - 3].value = iterator - 1;
            }
            if(var.isArray){
                iterator = iterator + var.end - var.begin + 1;
            }
        }
        memory_array.push_back(ArrayRow(iterator, "RTRN", memory->names[index_procedure], false, false, false, 0));
        iterator++;
        index_procedure++;
    }
    memory_array.push_back(ArrayRow(iterator, "END", "END", NULL, NULL, NULL, NULL));
    std::cout << "\x1b[32mMemory Array Creator completed.\x1b[0m" << std::endl << std::endl;
}