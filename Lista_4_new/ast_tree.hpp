#ifndef AST_TREE_HPP
#define AST_TREE_HPP

#include <memory>
#include <vector>
#include <string>


// Funkcja pomocnicza do wypisywania drzewa
void printWithIndent(const std::string& text, int indent = 0);

// Base class for AST nodes
class NodeAST {
    public:
        virtual ~NodeAST() = default;
        virtual void traverse(int indent = 0) const = 0;
        virtual std::string type() const = 0;

    protected:
        NodeAST() = default; // Protected constructor to prevent direct instantiation
};

class ExpressionNode : public NodeAST {
    public:
        virtual ~ExpressionNode() = default;
};

class ValueNode : public ExpressionNode {
    public:
        long long value;
        
        ValueNode(long long val);
        virtual ~ValueNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class IdentifierNode : public ExpressionNode {
    public:
        std::string* name;
        ExpressionNode * index;

        IdentifierNode(std::string* idName);
        IdentifierNode(std::string* idName, ExpressionNode * idx);
        virtual ~IdentifierNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class BinaryExpressionNode : public ExpressionNode {
    public:
        ExpressionNode * leftOperand;
        ExpressionNode * rightOperand;
        std::string opr;

        BinaryExpressionNode(ExpressionNode * left, ExpressionNode * right, std::string op);
        virtual ~BinaryExpressionNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ConditionNode : public NodeAST {
    public:
        ExpressionNode * leftOperand;
        ExpressionNode * rightOperand;
        std::string opr;

        ConditionNode(ExpressionNode * left, ExpressionNode * right, std::string op);
        virtual ~ConditionNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class DeclarationNode : public NodeAST {
    public:
        IdentifierNode * identifier;
        long long arraySize;
        long long arrayBegin;
        long long arrayEnd;

        DeclarationNode(IdentifierNode * id, long long begin = -1, long long end = -1);
        virtual ~DeclarationNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class CommandNode : public NodeAST {
    public:
        virtual ~CommandNode() = default;
};

class CommandsNode : public CommandNode {
    public:
        std::vector<CommandNode *> body;

        CommandsNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ReadNode : public CommandNode {
    public:
        IdentifierNode * identifier;

        ReadNode(IdentifierNode * id);
        virtual ~ReadNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class WriteNode : public CommandNode {
    public:
        ExpressionNode * expression;

        WriteNode(ExpressionNode * expr);
        virtual ~WriteNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ProcedureCallArguments : public NodeAST {
    public:
        std::vector<ExpressionNode *> args;

        ProcedureCallArguments() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ProcedureCallNode : public CommandNode {
    public:
        std::string* procedureName; // Name of the procedure being called
        ProcedureCallArguments* arguments; // Arguments passed to the procedure

        ProcedureCallNode(std::string* procName, ProcedureCallArguments* args);
        virtual ~ProcedureCallNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class RepeatUntilNode : public CommandNode {
    public:
        CommandsNode* commands; // Commands to execute in the loop
        ConditionNode * condition; // The condition that ends the loop

        RepeatUntilNode(ConditionNode * cond, CommandsNode* body);
        virtual ~RepeatUntilNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ForUpNode : public CommandNode {
    public:
        std::string * iterator;
        ExpressionNode * from;
        ExpressionNode * to;
        CommandsNode * commands;

        ForUpNode(std::string * i, ExpressionNode * begin, ExpressionNode * end, CommandsNode * body);
        virtual ~ForUpNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ForDownNode : public CommandNode {
    public:
        std::string * iterator;
        ExpressionNode * from;
        ExpressionNode * to;
        CommandsNode * commands;

        ForDownNode(std::string * i, ExpressionNode * begin, ExpressionNode * end, CommandsNode * body);
        virtual ~ForDownNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class WhileNode : public CommandNode {
    public:
        ConditionNode * condition; // The condition for the while loop
        CommandsNode* commands; // Commands to execute in the loop

        WhileNode(ConditionNode * cond, CommandsNode* body);
        virtual ~WhileNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class IfNode : public CommandNode {
    public:
        ConditionNode * condition;
        CommandsNode* thenCommands;
        CommandsNode* elseCommands;

        IfNode(ConditionNode * cond, CommandsNode* ifTrue, CommandsNode* ifFalse);
        virtual ~IfNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class AssignmentNode : public CommandNode {
    public:
        IdentifierNode * identifier;
        ExpressionNode * expression;

        AssignmentNode(IdentifierNode * id, ExpressionNode * expr);
        virtual ~AssignmentNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class DeclarationsNode : public NodeAST {
    public:
        std::vector<DeclarationNode *> declarations;

        DeclarationsNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class MainNode : public NodeAST {
    public:
        DeclarationsNode *decl;
        CommandsNode *body;

        MainNode(DeclarationsNode * decl_node, CommandsNode * cmd);
        virtual ~MainNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ArgumentNode : public NodeAST {
    public:
        std::string* argumentName;
        bool isArray;

        ArgumentNode(std::string* argName, bool arrayFlag = false);
        virtual ~ArgumentNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ArgumentsNode : public NodeAST {
    public:
        std::vector<ArgumentNode *> arguments;

        ArgumentsNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ProcedureHeadNode : public NodeAST {
    public:
        std::string* name;
        ArgumentsNode* arguments;

        ProcedureHeadNode(std::string* proc_name, ArgumentsNode *args);
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ProcedureNode : public NodeAST {
    public:
        ProcedureHeadNode *arguments;
        DeclarationsNode* declarations;
        CommandsNode* commands;

        ProcedureNode(ProcedureHeadNode* args, DeclarationsNode* decl, CommandsNode* body);
        virtual ~ProcedureNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ProceduresNode : public NodeAST {
    public:
        std::vector<ProcedureNode *> procedures;

        ProceduresNode() = default;
        virtual ~ProceduresNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;
};

class ProgramNode : public NodeAST {
    public:
        ProceduresNode * procedures;
        MainNode * mainBlock;

        ProgramNode();
        virtual ~ProgramNode() = default;
        virtual void traverse(int indent = 0) const override;
        virtual std::string type() const override;

        void addProcedures(ProceduresNode * proc);
        void addMain(MainNode * main);
};

#endif // AST_TREE_HPP
