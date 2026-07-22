#include "executor.hpp"
#include "ast.hpp"
#include <algorithm>
#include <cctype>
#include <stdexcept>

// ============ Environment ============

Environment::Environment()
{
    register_builtins();
}

void Environment::register_builtins()
{
    // str-upper(str) -> str
    m_builtins["str-upper"] = [](const std::vector<Value> &args) -> Value
    {
        if (args.size() != 1 || !std::holds_alternative<std::string>(args[0]))
            throw std::runtime_error(
                "str-upper expects 1 string argument");
        std::string s = std::get<std::string>(args[0]);
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c)
                       { return std::toupper(c); });
        return s;
    };

    // str-equal(str, str) -> bool
    m_builtins["str-equal"] = [](const std::vector<Value> &args) -> Value
    {
        if (args.size() != 2 || !std::holds_alternative<std::string>(args[0]) ||
            !std::holds_alternative<std::string>(args[1]))
            throw std::runtime_error(
                "str-equal expects 2 string arguments");
        return std::get<std::string>(args[0]) ==
               std::get<std::string>(args[1]);
    };

    // bool-not(bool) -> bool
    m_builtins["bool-not"] = [](const std::vector<Value> &args) -> Value
    {
        if (args.size() != 1 || !std::holds_alternative<bool>(args[0]))
            throw std::runtime_error(
                "bool-not expects 1 bool argument");
        return !std::get<bool>(args[0]);
    };

    // bool-true() -> bool
    m_builtins["bool-true"] = [](const std::vector<Value> &args) -> Value
    {
        if (args.size() != 0)
            throw std::runtime_error(
                "bool-true expects 0 arguments");
        return true;
    };

    // stdio-readline(var-ref) -> void (handled specially by ReadLineStmt)
    // Register it for completeness but it won't be called via CallExpr
    m_builtins["stdio-readline"] = [](const std::vector<Value> &) -> Value
    {
        throw std::runtime_error(
            "stdio-readline should not be called as an expression");
    };

    // stdio-writeline(str) -> void (handled specially by WriteLineStmt)
    m_builtins["stdio-writeline"] = [](const std::vector<Value> &) -> Value
    {
        throw std::runtime_error(
            "stdio-writeline should not be called as an expression");
    };
}

void Environment::set_var(const std::string &name, const Value &val)
{
    m_vars[name] = val;
}

Value Environment::get_var(const std::string &name) const
{
    auto it = m_vars.find(name);
    if (it == m_vars.end())
        throw std::runtime_error("Undefined variable: $" + name);
    return it->second;
}

Value Environment::call_builtin(const std::string &name,
                                const std::vector<Value> &args) const
{
    auto it = m_builtins.find(name);
    if (it == m_builtins.end())
        throw std::runtime_error("Unknown built-in function: " + name);
    return it->second(args);
}

// ============ AST Node evaluate() implementations ============

// Exception thrown by loop-break to escape a while loop
class LoopBreakException : public std::exception
{
public:
    const char *what() const noexcept override
    {
        return "loop-break";
    }
};

Value VariableRef::evaluate(Environment &env)
{
    return env.get_var(name);
}

Value StringLiteral::evaluate(Environment & /*env*/)
{
    return value;
}

Value BoolLiteral::evaluate(Environment & /*env*/)
{
    return value;
}

Value CallExpr::evaluate(Environment &env)
{
    std::vector<Value> evaluated_args;
    for (auto &arg : arguments)
    {
        evaluated_args.push_back(arg->evaluate(env));
    }
    return env.call_builtin(func_name, evaluated_args);
}

Value Block::evaluate(Environment &env)
{
    Value last_result = std::string("");
    for (auto &stmt : statements)
    {
        last_result = stmt->evaluate(env);
    }
    return last_result;
}

Value VariableDecl::evaluate(Environment &env)
{
    Value init_val = initializer->evaluate(env);
    env.set_var(name, init_val);
    return init_val;
}

Value WhileLoop::evaluate(Environment &env)
{
    Value cond_result = condition->evaluate(env);
    while (std::holds_alternative<bool>(cond_result) &&
           std::get<bool>(cond_result))
    {
        try
        {
            body->evaluate(env);
        }
        catch (const LoopBreakException &)
        {
            break;
        }
        cond_result = condition->evaluate(env);
    }
    return std::string("");
}

Value IfStmt::evaluate(Environment &env)
{
    Value cond_result = condition->evaluate(env);
    if (std::holds_alternative<bool>(cond_result) &&
        std::get<bool>(cond_result))
    {
        return then_block->evaluate(env);
    }
    else
    {
        return else_block->evaluate(env);
    }
}

Value LoopBreak::evaluate(Environment & /*env*/)
{
    throw LoopBreakException();
}

Value ReadLineStmt::evaluate(Environment &env)
{
    std::string line;
    std::getline(std::cin, line);
    env.set_var(var_name, line);
    return line;
}

Value WriteLineStmt::evaluate(Environment &env)
{
    Value val = expr->evaluate(env);
    if (std::holds_alternative<std::string>(val))
        std::cout << std::get<std::string>(val) << std::endl;
    else if (std::holds_alternative<bool>(val))
        std::cout << (std::get<bool>(val) ? "true" : "false") << std::endl;
    return val;
}

Value FunctionDef::evaluate(Environment & /*env*/)
{
    // Function definitions are handled by Program::evaluate.
    // Individual evaluate() is a no-op.
    return true;
}

Value Program::evaluate(Environment &env)
{
    // Find the main function and execute its body
    for (auto &fn : functions)
    {
        if (fn->name == "main")
        {
            return fn->body->evaluate(env);
        }
    }
    throw std::runtime_error("No main function defined");
}