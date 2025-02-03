#ifndef MEMORY_ARRAY_HPP
#define MEMORY_ARRAY_HPP

#include <memory>
#include <vector>
#include <string>
#include <limits>
#include "memory_allocator.hpp"
#include "semantic_analyser.hpp"

class ArrayRow {
    public:
        long long num;
        std::string name;
        std::string proc;
        long long val = 0;
        bool share = false;
        long long begin;
        bool isArray;
        bool isJump = false;

        ArrayRow(long long num, std::string name, std::string proc, long long begin, bool isArray);
};

class MemoryArray {
    public:
        std::vector<ArrayRow> memory_array;

        MemoryArray() = default;
        void addVariable();
        void makeMemoryArray(Memory* memory);
        void printMemoryArray();
};

#endif // MEMORY_ARRAY_HPP
