#pragma once
#include "token.hpp"
#include "ast.hpp"
#include <vector>
#include <memory>

class Parser
{
public:
    explicit Parser(const std::vector<Token> &tokens);
    std::unique_ptr<Program> parse_program();

private:
    std::vector<Token> m_tokens;
    size_t m_pos = 0;

    Token peek() const;
    Token advance();
    Token previous() const;
    bool is_at_end() const;
    bool check(TokenType type) const;
    bool match(TokenType type);
    Token consume(TokenType type, const std::string &error_msg);

    // Statements
    std::unique_ptr<FunctionDef> parse_function_def();
    ASTPtr parse_statement();
    ASTPtr parse_local_var();
    ASTPtr parse_while();
    ASTPtr parse_block();
    ASTPtr parse_readline();
    ASTPtr parse_writeline();
    ASTPtr parse_if();
    ASTPtr parse_loop_break();

    // Expressions
    ASTPtr parse_expression();
    ASTPtr parse_call();
    ASTPtr parse_primary();
};