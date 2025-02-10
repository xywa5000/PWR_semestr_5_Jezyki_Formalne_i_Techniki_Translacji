#include "ast_tree.hpp"
#include <iostream>
#include <string>

void printWithIndent(const std::string& text, int indent) {
    std::cout << std::string(indent * 2, ' ') << text << std::endl;
}

// Implementation of ValueNode
ValueNode::ValueNode(long long val) : value(val) {}

void ValueNode::traverse(int indent) const {
    printWithIndent("ValueNode: " + std::to_string(value), indent);
}

std::string ValueNode::type() const {
    return "ValueNode";
}

// Implementation of IdentifierNode
IdentifierNode::IdentifierNode(std::string* idName)
    : name(idName), index(nullptr) {}

IdentifierNode::IdentifierNode(std::string* idName, ExpressionNode* idx)
    : name(idName), index(idx) {}

void IdentifierNode::traverse(int indent) const {
    printWithIndent("IdentifierNode: " + (name ? *name : "<null>"), indent);
    if (index) {
        index->traverse(indent + 1);
    }
}

std::string IdentifierNode::type() const {
    return "IdentifierNode";
}

// Implementation of BinaryExpressionNode
BinaryExpressionNode::BinaryExpressionNode(ExpressionNode* left, ExpressionNode* right, std::string op)
    : leftOperand(left), rightOperand(right), opr(op) {}

void BinaryExpressionNode::traverse(int indent) const {
    printWithIndent("BinaryExpressionNode: " + opr, indent);
    if (leftOperand) {
        leftOperand->traverse(indent + 1);
    }
    if (rightOperand) {
        rightOperand->traverse(indent + 1);
    }
}

std::string BinaryExpressionNode::type() const {
    return "BinaryExpressionNode";
}

// Implementation of ConditionNode
ConditionNode::ConditionNode(ExpressionNode* left, ExpressionNode* right, std::string op)
    : leftOperand(left), rightOperand(right), opr(op) {}

void ConditionNode::traverse(int indent) const {
    printWithIndent("ConditionNode: " + opr, indent);
    if (leftOperand) {
        leftOperand->traverse(indent + 1);
    }
    if (rightOperand) {
        rightOperand->traverse(indent + 1);
    }
}

std::string ConditionNode::type() const {
    return "ConditionNode";
}

// Implementation of DeclarationNode
DeclarationNode::DeclarationNode(IdentifierNode* id, long long begin, long long end, bool arr)
    : identifier(id), arrayBegin(begin), arrayEnd(end) , array(arr) {}

void DeclarationNode::traverse(int indent) const {
    printWithIndent("DeclarationNode:", indent);
    if (identifier) {
        identifier->traverse(indent + 1);
    }
    printWithIndent("ArrayBegin: " + std::to_string(arrayBegin) + " ArrayEnd: " + std::to_string(arrayEnd), indent + 1);
}

std::string DeclarationNode::type() const {
    return "DeclarationNode";
}

// Implementation of CommandsNode
void CommandsNode::traverse(int indent) const {
    printWithIndent("CommandsNode:", indent);
    for (const auto& c : body) {
         c->traverse(indent + 1);
    }
}

std::string CommandsNode::type() const {
    return "CommandsNode";
}

// Implementation of ReadNode
ReadNode::ReadNode(IdentifierNode* id) : identifier(id) {}

void ReadNode::traverse(int indent) const {
    printWithIndent("ReadNode:", indent);
    if (identifier) {
        identifier->traverse(indent + 1);
    }
}

std::string ReadNode::type() const {
    return "ReadNode";
}

// Implementation of WriteNode
WriteNode::WriteNode(ExpressionNode* expr) : expression(expr) {}

void WriteNode::traverse(int indent) const {
    printWithIndent("WriteNode:", indent);
    if (expression) {
        expression->traverse(indent + 1);
    }
}

std::string WriteNode::type() const {
    return "WriteNode";
}

// Implementation of ProcedureCallArguments
void ProcedureCallArguments::traverse(int indent) const {
    printWithIndent("ProcedureCallArguments:", indent);
    for (const auto& c : args) {
         c->traverse(indent + 1);
    }
}

std::string ProcedureCallArguments::type() const {
    return "ProcedureCallArguments";
}

// Implementation of ProcedureCallNode
ProcedureCallNode::ProcedureCallNode(std::string* procName, ProcedureCallArguments* args)
    : procedureName(procName), arguments(args) {}

void ProcedureCallNode::traverse(int indent) const {
    printWithIndent("ProcedureCallNode: " + (procedureName ? *procedureName : "<null>"), indent);
    if (arguments) {
        arguments->traverse(indent + 1);
    }
}

std::string ProcedureCallNode::type() const {
    return "ProcedureCallNode";
}

// Implementation of RepeatUntilNode
RepeatUntilNode::RepeatUntilNode(ConditionNode* cond, CommandsNode* body)
    : condition(cond), commands(body) {}

void RepeatUntilNode::traverse(int indent) const {
    printWithIndent("RepeatUntilNode:", indent);
    if (condition) {
        condition->traverse(indent + 1);
    }
    if (commands) {
        commands->traverse(indent + 1);
    }
}

std::string RepeatUntilNode::type() const {
    return "RepeatUntilNode";
}

// Implementation of ForUpNode
ForUpNode::ForUpNode(std::string * i, ExpressionNode* begin, ExpressionNode* end, CommandsNode* body)
    : iterator(i), from(begin), to(end), commands(body) {}

void ForUpNode::traverse(int indent) const {
    printWithIndent("ForUpNode: Iterator: " + (iterator ? *iterator : "<null>"), indent);
    if (from) {
        from->traverse(indent + 1);
    }
    if (to) {
        to->traverse(indent + 1);
    }
    if (commands) {
        commands->traverse(indent + 1);
    }
}

std::string ForUpNode::type() const {
    return "ForUpNode";
}

// Implementation of ForDownNode
ForDownNode::ForDownNode(std::string * i, ExpressionNode* begin, ExpressionNode* end, CommandsNode* body)
    : iterator(i), from(begin), to(end), commands(body) {}

void ForDownNode::traverse(int indent) const {
    printWithIndent("ForDownNode: Iterator: " + (iterator ? *iterator : "<null>"), indent);
    if (from) {
        from->traverse(indent + 1);
    }
    if (to) {
        to->traverse(indent + 1);
    }
    if (commands) {
        commands->traverse(indent + 1);
    }
}

std::string ForDownNode::type() const {
    return "ForDownNode";
}

// Implementation of WhileNode
WhileNode::WhileNode(ConditionNode* cond, CommandsNode* body)
    : condition(cond), commands(body) {}

void WhileNode::traverse(int indent) const {
    printWithIndent("WhileNode:", indent);
    if (condition) {
        condition->traverse(indent + 1);
    }
    if (commands) {
        commands->traverse(indent + 1);
    }
}

std::string WhileNode::type() const {
    return "WhileNode";
}

// Implementation of IfNode
IfNode::IfNode(ConditionNode* cond, CommandsNode* ifTrue, CommandsNode* ifFalse)
    : condition(cond), thenCommands(ifTrue), elseCommands(ifFalse) {}

void IfNode::traverse(int indent) const {
    printWithIndent("IfNode:", indent);
    if (condition) {
        condition->traverse(indent + 1);
    }
    if (thenCommands) {
        printWithIndent("Then:", indent + 1);
        thenCommands->traverse(indent + 2);
    }
    if (elseCommands) {
        printWithIndent("Else:", indent + 1);
        elseCommands->traverse(indent + 2);
    }
}

std::string IfNode::type() const {
    return "IfNode";
}

// Implementation of AssignmentNode
AssignmentNode::AssignmentNode(IdentifierNode* id, ExpressionNode* expr)
    : identifier(id), expression(expr) {}

void AssignmentNode::traverse(int indent) const {
    printWithIndent("AssignmentNode:", indent);
    if (identifier) {
        identifier->traverse(indent + 1);
    }
    if (expression) {
        expression->traverse(indent + 1);
    }
}

std::string AssignmentNode::type() const {
    return "AssignmentNode";
}

// Implementation of DeclarationsNode
void DeclarationsNode::traverse(int indent) const {
    printWithIndent("DeclarationsNode:", indent);
    for (const auto& c : declarations) {
         c->traverse(indent + 1);
    }
}

std::string DeclarationsNode::type() const {
    return "DeclarationsNode";
}

// Implementation of MainNode
MainNode::MainNode(DeclarationsNode * decl_node, CommandsNode * cmd)
    : decl(decl_node), body(cmd) {}

void MainNode::traverse(int indent) const {
    printWithIndent("MainNode:", indent);
    decl->traverse(indent + 1);
    body->traverse(indent + 1);
}

std::string MainNode::type() const {
    return "MainNode";
}


// Implementation of ArgumentNode
ArgumentNode::ArgumentNode(std::string* argName, bool arrayFlag)
    : argumentName(argName), isArray(arrayFlag) {}

void ArgumentNode::traverse(int indent) const {
    printWithIndent("ArgumentNode: " + (argumentName ? *argumentName : "<null>") + " IsArray: " + std::to_string(isArray), indent);
}

std::string ArgumentNode::type() const {
    return "ArgumentNode";
}



// ArgumentsNode::traverse ??
void ArgumentsNode::traverse(int indent) const { 
    printWithIndent("ArgumentsNode", indent);
    for (const auto& a : arguments) {
        a->traverse(indent + 1);
    }
}

std::string ArgumentsNode::type() const {
    return "ArgumentsNode";
}

// Implementation of ProcedureHeadNode
ProcedureHeadNode::ProcedureHeadNode(std::string* proc_name, ArgumentsNode* args)
    : name(proc_name), arguments(args) {}

void ProcedureHeadNode::traverse(int indent) const {
    printWithIndent("ProcedureHeadNode: " + (name ? *name : "<null>"), indent);
    if (arguments) {
        arguments->traverse(indent + 1);
    }
}

std::string ProcedureHeadNode::type() const {
    return "ProcedureHeadNode";
}

// Implementation of ProcedureNode
ProcedureNode::ProcedureNode(ProcedureHeadNode* args, DeclarationsNode* decl, CommandsNode* body)
    : arguments(args), declarations(decl), commands(body) {}

void ProcedureNode::traverse(int indent) const {
    printWithIndent("ProcedureNode:", indent);
    if (arguments) {
        arguments->traverse(indent + 1);
    }
    if (declarations) {
        declarations->traverse(indent + 1);
    }
    if (commands) {
        commands->traverse(indent + 1);
    }
}

std::string ProcedureNode::type() const {
    return "ProcedureNode";
}

// Implementation of ProceduresNode
void ProceduresNode::traverse(int indent) const {
    printWithIndent("ProceduresNode:", indent);
    for (const auto& procedure : procedures) {
        procedure->traverse(indent + 1);
    }
}

std::string ProceduresNode::type() const {
    return "ProceduresNode";
}

// Implementation of ProgramNode
ProgramNode::ProgramNode() {}

void ProgramNode::addProcedures(ProceduresNode* proc) {
    procedures = proc;
}

void ProgramNode::addMain(MainNode* main) {
    mainBlock = main;
}

void ProgramNode::traverse(int indent) const {
    std::cout << "\x1b[33mAST Tree:\x1b[0m" << std::endl;
    printWithIndent("ProgramNode:", indent);
    if (procedures) {
        procedures->traverse(indent + 1);
    }
    if (mainBlock) {
        printWithIndent("Main block:", indent + 1);
        mainBlock->traverse(indent + 2);
    }
    std::cout << std::endl;
}

std::string ProgramNode::type() const {
    return "ProgramNode";
}
