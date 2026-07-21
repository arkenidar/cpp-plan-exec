#pragma once
#include "token.hpp"
#include <vector>
#include <string>

class Lexer
{
public:
    explicit Lexer(const std::string &source);
    std::vector<Token> tokenize();

private:
    std::string m_source;
    size_t m_pos = 0;
    int m_line = 1;
    int m_col = 1;

    char peek() const;
    char advance();
    bool is_at_end() const;
    void skip_whitespace();
    void skip_line_comment();

    Token read_string();
    Token read_identifier_or_keyword();
    Token next_token();
};