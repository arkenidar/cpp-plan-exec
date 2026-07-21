#pragma once
#include <string>
#include <map>
#include <variant>
#include <functional>
#include <vector>
#include <iostream>

// Value type for runtime results
using Value = std::variant<std::string, bool>;

// Environment: symbol table for variables
class Environment
{
public:
    Environment();
    void set_var(const std::string &name, const Value &val);
    Value get_var(const std::string &name) const;

    // Access to built-in functions (called by CallExpr evaluate)
    Value call_builtin(const std::string &name,
                       const std::vector<Value> &args) const;

private:
    std::map<std::string, Value> m_vars;
    mutable std::map<std::string,
                     std::function<Value(const std::vector<Value> &)>>
        m_builtins;

    void register_builtins();
};