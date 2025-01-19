#ifndef AST_TREE_HPP
#define AST_TREE_HPP

#include <memory>
#include <vector>
#include <string>

// Base class for AST nodes
class NodeAST {
public:
    virtual ~NodeAST() = default;

    // Pure virtual method to be implemented by derived classes
    virtual void accept(class Visitor &visitor) const = 0;

protected:
    NodeAST() = default; // Protected constructor to prevent direct instantiation
};

#endif // AST_TREE_HPP
