#ifndef MEMORY_ALLOCATOR_HPP
#define MEMORY_ALLOCATOR_HPP

#include <memory>
#include <vector>
#include <string>
#include <limits>

class VariableRow {
    public:
        std::string name;       //nazwa zmiennej
        bool isArray;           //czy jest tablicą
        bool isIterator;        //czy jest iteratorem
        long long begin;        //początek tablicy
        long long end;          //koniec tablicy
        bool hasValue;          //czy ma przypisaną wartość
        bool firstIn = false;   //czy do zmiennej przypisywana jest wartość
        bool firstOut = false;  //czy ze zmiennej odczytywana jest wartość
        //TODO:
        //checkDuplicates()
        //firstIn and firstOut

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
        std::vector<std::string>::iterator findInNames(std::string name);
};

#endif // MEMORY_ALLOCATOR_HPP
