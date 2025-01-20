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

class ProgramNode {

};

class ProceduresNode {

};

class MainNode {

};

class ProcedureNode {

};

class ExpressionNode {

};

class ConditionNode {

};

class CommandsNode {

};

class CommandNode {

};

class ProcedureHeadNode {

};

class ProcedureCallNode {

};

class ProcedureCallArguments {

};

class ArgumentsNode {

};

class DeclarationsNode {

};

class IdentifierNode {

};


#endif // AST_TREE_HPP
