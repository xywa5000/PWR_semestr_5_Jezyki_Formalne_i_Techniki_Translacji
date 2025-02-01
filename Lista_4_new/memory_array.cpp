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

ArrayRow::ArrayRow(long long num, std::string name, std::string proc, long long begin, bool isArray)
    : num(num), name(name), proc(proc), begin(begin), isArray(isArray) {}


void MemoryArray::printMemoryArray() {
    for(const auto& row : memory_array){
        std::cout << "num: " << row.num << "; ";
        std::cout << "name: " << row.name << "; ";
        std::cout << "proc: " << row.proc << "; ";
        std::cout << "begin: " << row.begin << "; ";
        std::cout << "isArray: " << row.isArray << "; ";
        std::cout << "share: " << row.share << "; ";
        std::cout << std::endl;
    }
}

void MemoryArray::makeMemoryArray(Memory* memory) {
    long long iterator = 10;
    long long index = 0;
    for(const auto& procedure : memory->stacks){
        // Pobiera index w stacks
        // std::size_t index = std::distance(memory->stacks.begin(), std::find(memory->stacks.begin(), memory->stacks.end(), procedure));
        for(const auto& var : procedure){
            memory_array.push_back(ArrayRow(iterator, var.name, memory->names[index], var.begin, var.isArray));
            // Sprawdzenie czy share == true
        }
        index++;
    }
}