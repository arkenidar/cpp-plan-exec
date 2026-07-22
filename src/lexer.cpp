#include "lexer.hpp"
#include <cctype>
#include <stdexcept>

Lexer::Lexer(const std::string &source)
    : m_source(source) {}

char Lexer::peek() const
{
    if (is_at_end())
        return '\0';
    return m_source[m_pos];
}

char Lexer::advance()
{
    char c = peek();
    m_pos++;
    m_col++;
    return c;
}

bool Lexer::is_at_end() const
{
    return m_pos >= m_source.size();
}

void Lexer::skip_whitespace()
{
    while (!is_at_end() && std::isspace(peek()))
    {
        if (peek() == '\n')
        {
            m_line++;
            m_col = 1;
        }
        advance();
    }
}

void Lexer::skip_line_comment()
{
    // Skip // style comments
    while (!is_at_end() && peek() != '\n')
    {
        advance();
    }
}

Token Lexer::read_string()
{
    Token tok;
    tok.type = TokenType::STRING_LITERAL;
    tok.line = m_line;
    tok.col = m_col;

    advance(); // skip opening "
    while (!is_at_end() && peek() != '"')
    {
        if (peek() == '\n')
        {
            throw std::runtime_error("Unterminated string literal at line " +
                                     std::to_string(m_line));
        }
        tok.value += advance();
    }
    if (is_at_end())
    {
        throw std::runtime_error("Unterminated string literal at line " +
                                 std::to_string(m_line));
    }
    advance(); // skip closing "
    return tok;
}

Token Lexer::read_identifier_or_keyword()
{
    Token tok;
    tok.type = TokenType::IDENTIFIER;
    tok.line = m_line;
    tok.col = m_col;

    while (!is_at_end() && (std::isalnum(peek()) || peek() == '_' ||
                            peek() == '-'))
    {
        tok.value += advance();
    }

    // Check for keywords
    if (tok.value == "func-def")
        tok.type = TokenType::FUNC_DEF;
    else if (tok.value == "local-var")
        tok.type = TokenType::LOCAL_VAR;
    else if (tok.value == "while")
        tok.type = TokenType::WHILE;
    else if (tok.value == "condition")
        tok.type = TokenType::CONDITION;
    else if (tok.value == "code-block")
        tok.type = TokenType::CODE_BLOCK;
    else if (tok.value == "stdio-readline")
        tok.type = TokenType::STDIO_READLINE;
    else if (tok.value == "stdio-writeline")
        tok.type = TokenType::STDIO_WRITELINE;
    else if (tok.value == "str-upper")
        tok.type = TokenType::STR_UPPER;
    else if (tok.value == "str-equal")
        tok.type = TokenType::STR_EQUAL;
    else if (tok.value == "bool-not")
        tok.type = TokenType::BOOL_NOT;
    else if (tok.value == "bool-true")
        tok.type = TokenType::BOOL_TRUE;
    else if (tok.value == "if")
        tok.type = TokenType::IF;
    else if (tok.value == "loop-break")
        tok.type = TokenType::LOOP_BREAK;
    else if (tok.value == "true")
        tok.type = TokenType::TRUE_LIT;
    else if (tok.value == "false")
        tok.type = TokenType::FALSE_LIT;

    return tok;
}

Token Lexer::next_token()
{
    skip_whitespace();

    if (is_at_end())
    {
        Token tok;
        tok.type = TokenType::END_OF_FILE;
        tok.line = m_line;
        tok.col = m_col;
        return tok;
    }

    char c = peek();

    // Handle line comments
    if (c == '/' && m_pos + 1 < m_source.size() && m_source[m_pos + 1] == '/')
    {
        skip_line_comment();
        return next_token();
    }

    // String literals
    if (c == '"')
    {
        return read_string();
    }

    // Identifiers and keywords
    if (std::isalpha(c) || c == '_')
    {
        return read_identifier_or_keyword();
    }

    // Single-character tokens
    switch (c)
    {
    case '(':
        advance();
        return Token{TokenType::LPAREN, "(", m_line, m_col - 1};
    case ')':
        advance();
        return Token{TokenType::RPAREN, ")", m_line, m_col - 1};
    case '{':
        advance();
        return Token{TokenType::LBRACE, "{", m_line, m_col - 1};
    case '}':
        advance();
        return Token{TokenType::RBRACE, "}", m_line, m_col - 1};
    case ',':
        advance();
        return Token{TokenType::COMMA, ",", m_line, m_col - 1};
    case ';':
        advance();
        return Token{TokenType::SEMICOLON, ";", m_line, m_col - 1};
    case '$':
        advance();
        return Token{TokenType::DOLLAR, "$", m_line, m_col - 1};
    default:
        advance();
        return Token{TokenType::UNKNOWN, std::string(1, c), m_line,
                     m_col - 1};
    }
}

std::vector<Token> Lexer::tokenize()
{
    std::vector<Token> tokens;
    while (true)
    {
        Token tok = next_token();
        tokens.push_back(tok);
        if (tok.type == TokenType::END_OF_FILE)
            break;
    }
    return tokens;
}