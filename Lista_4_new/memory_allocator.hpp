#ifndef MEMORY_ALLOCATOR_HPP
#define MEMORY_ALLOCATOR_HPP

#include <memory>
#include <vector>
#include <string>

class VariableRow {
    public:
        std::string name;
        bool isArray;
        bool isIterator;
        long long begin;
        long long end;
        bool hasValue;
        

        VariableRow(std::string name, bool isArray, bool isIterator, long long begin = 0, long long end = 0, bool hasValue = false);
        ~VariableRow() = default;
        void printVariableRow();
};

class ProcCallRow {
    public:
        std::string varName;
        bool isArray;

        ProcCallRow(std::string name, bool array);
        ~ProcCallRow() = default;
        void printProcCallRow();
};

class Memory {
    public:
        std::vector<std::string> names;
        std::vector<std::vector<VariableRow>> stacks;
        std::vector<std::vector<ProcCallRow>> calls;

        Memory() = default;
        ~Memory() = default;
        void printMemory();
        bool checkDuplicates();
        std::vector<VariableRow>::iterator findInStacks(std::string name);
};

#endif // MEMORY_ALLOCATOR_HPP
