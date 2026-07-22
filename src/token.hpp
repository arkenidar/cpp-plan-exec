#pragma once
#include <string>

enum class TokenType
{
    // Keywords
    FUNC_DEF,
    LOCAL_VAR,
    WHILE,
    CONDITION,
    CODE_BLOCK,
    STDIO_READLINE,
    STDIO_WRITELINE,
    STR_UPPER,
    STR_EQUAL,
    BOOL_NOT,
    BOOL_TRUE,
    TRUE_LIT,
    FALSE_LIT,
    IF,
    LOOP_BREAK,

    // Symbols
    LPAREN,    // (
    RPAREN,    // )
    LBRACE,    // {
    RBRACE,    // }
    COMMA,     // ,
    SEMICOLON, // ;
    DOLLAR,    // $

    // Literals
    STRING_LITERAL,
    IDENTIFIER,

    // Special
    END_OF_FILE,
    UNKNOWN
};

struct Token
{
    TokenType type;
    std::string value;
    int line;
    int col;
};

inline std::string token_type_name(TokenType t)
{
    switch (t)
    {
    case TokenType::FUNC_DEF:
        return "FUNC_DEF";
    case TokenType::LOCAL_VAR:
        return "LOCAL_VAR";
    case TokenType::WHILE:
        return "WHILE";
    case TokenType::CONDITION:
        return "CONDITION";
    case TokenType::CODE_BLOCK:
        return "CODE_BLOCK";
    case TokenType::STDIO_READLINE:
        return "STDIO_READLINE";
    case TokenType::STDIO_WRITELINE:
        return "STDIO_WRITELINE";
    case TokenType::STR_UPPER:
        return "STR_UPPER";
    case TokenType::STR_EQUAL:
        return "STR_EQUAL";
    case TokenType::BOOL_NOT:
        return "BOOL_NOT";
    case TokenType::BOOL_TRUE:
        return "BOOL_TRUE";
    case TokenType::TRUE_LIT:
        return "TRUE_LIT";
    case TokenType::FALSE_LIT:
        return "FALSE_LIT";
    case TokenType::IF:
        return "IF";
    case TokenType::LOOP_BREAK:
        return "LOOP_BREAK";
    case TokenType::LPAREN:
        return "LPAREN";
    case TokenType::RPAREN:
        return "RPAREN";
    case TokenType::LBRACE:
        return "LBRACE";
    case TokenType::RBRACE:
        return "RBRACE";
    case TokenType::COMMA:
        return "COMMA";
    case TokenType::SEMICOLON:
        return "SEMICOLON";
    case TokenType::DOLLAR:
        return "DOLLAR";
    case TokenType::STRING_LITERAL:
        return "STRING_LITERAL";
    case TokenType::IDENTIFIER:
        return "IDENTIFIER";
    case TokenType::END_OF_FILE:
        return "END_OF_FILE";
    case TokenType::UNKNOWN:
        return "UNKNOWN";
    }
    return "???";
}