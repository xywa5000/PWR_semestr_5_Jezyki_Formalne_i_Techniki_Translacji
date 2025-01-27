#include "memory_allocator.hpp"
#include <memory>
#include <vector>
#include <string>

VariableRow::VariableRow(std::string name, bool isArray, bool isIterator, long long begin, long long end, bool hasValue)
    : name(name), isArray(isArray), isIterator(isIterator), begin(begin), end(end), hasValue(hasValue) {}

ProcCallRow::ProcCallRow(std::string name, bool array)
    : varName(name), isArray(array) {}
