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
        bool isShare = false;
        bool isArray;
        bool hasValue;
        long long value = 0;

        ArrayRow(long long num, std::string name, std::string proc, bool isShare, bool isArray, bool hasValue, long long value);
};

class MemoryArray {
    public:
        std::vector<ArrayRow> memory_array;
        long long start_number = 10;

        MemoryArray() = default;
        bool isArgument(std::string name, long long index_procedure, Memory* memory);
        void makeMemoryArray(Memory* memory);
        void printMemoryArray();
};

#endif // MEMORY_ARRAY_HPP
