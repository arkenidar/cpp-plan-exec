#pragma once
#include <memory>
#include <string>
#include <vector>
#include <variant>
#include <map>

// Forward declaration
class Environment;

// Value type for runtime results
using Value = std::variant<std::string, bool>;

// AST node base
class ASTNode
{
public:
    virtual ~ASTNode() = default;
    virtual Value evaluate(Environment &env) = 0;
};

using ASTPtr = std::unique_ptr<ASTNode>;

// ---- Expressions ----

// $variable
class VariableRef : public ASTNode
{
public:
    std::string name;
    VariableRef(const std::string &n) : name(n) {}
    Value evaluate(Environment &env) override;
};

// "string literal"
class StringLiteral : public ASTNode
{
public:
    std::string value;
    StringLiteral(const std::string &v) : value(v) {}
    Value evaluate(Environment &env) override;
};

// true / false
class BoolLiteral : public ASTNode
{
public:
    bool value;
    BoolLiteral(bool v) : value(v) {}
    Value evaluate(Environment &env) override;
};

// A function call: str-upper(expr), str-equal(expr, expr), bool-not(expr),
// etc.
class CallExpr : public ASTNode
{
public:
    std::string func_name;
    std::vector<ASTPtr> arguments;
    CallExpr(const std::string &fn, std::vector<ASTPtr> args)
        : func_name(fn), arguments(std::move(args))
    {
    }
    Value evaluate(Environment &env) override;
};

// ---- Statements ----

// { stmt1; stmt2; ... }
class Block : public ASTNode
{
public:
    std::vector<ASTPtr> statements;
    Block(std::vector<ASTPtr> stmts) : statements(std::move(stmts)) {}
    Value evaluate(Environment &env) override;
};

// local-var("name","initial-value");
class VariableDecl : public ASTNode
{
public:
    std::string name;
    ASTPtr initializer;
    VariableDecl(const std::string &n, ASTPtr init)
        : name(n), initializer(std::move(init))
    {
    }
    Value evaluate(Environment &env) override;
};

// while(condition{ expr }, code-block{ body });
class WhileLoop : public ASTNode
{
public:
    ASTPtr condition;

    // named "code-block" in the DSL, but semantically it's the body
    ASTPtr body;
    WhileLoop(ASTPtr cond, ASTPtr b)
        : condition(std::move(cond)), body(std::move(b))
    {
    }
    Value evaluate(Environment &env) override;
};

// if(condition{ expr }, code-block{ then }, code-block{ else });
class IfStmt : public ASTNode
{
public:
    ASTPtr condition;
    ASTPtr then_block;
    ASTPtr else_block;
    IfStmt(ASTPtr cond, ASTPtr then_b, ASTPtr else_b)
        : condition(std::move(cond)), then_block(std::move(then_b)),
          else_block(std::move(else_b))
    {
    }
    Value evaluate(Environment &env) override;
};

// loop-break
class LoopBreak : public ASTNode
{
public:
    Value evaluate(Environment &env) override;
};

// stdio-readline($var);
class ReadLineStmt : public ASTNode
{
public:
    std::string var_name;
    ReadLineStmt(const std::string &vn) : var_name(vn) {}
    Value evaluate(Environment &env) override;
};

// stdio-writeline(expr);
class WriteLineStmt : public ASTNode
{
public:
    ASTPtr expr;
    WriteLineStmt(ASTPtr e) : expr(std::move(e)) {}
    Value evaluate(Environment &env) override;
};

// ---- Top-level ----

// func-def("name","args",code-block{ ... });
class FunctionDef : public ASTNode
{
public:
    std::string name;
    std::string arg_name; // simplified: single parameter
    ASTPtr body;
    FunctionDef(const std::string &n, const std::string &a, ASTPtr b)
        : name(n), arg_name(a), body(std::move(b))
    {
    }
    Value evaluate(Environment &env) override;
};

// The whole program: a list of function definitions
class Program : public ASTNode
{
public:
    std::vector<std::unique_ptr<FunctionDef>> functions;
    Value evaluate(Environment &env) override;
};