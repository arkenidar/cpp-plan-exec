#include "parser.hpp"
#include <stdexcept>

Parser::Parser(const std::vector<Token> &tokens) : m_tokens(tokens) {}

Token Parser::peek() const
{
    return m_tokens[m_pos];
}

Token Parser::advance()
{
    return m_tokens[m_pos++];
}

Token Parser::previous() const
{
    return m_tokens[m_pos - 1];
}

bool Parser::is_at_end() const
{
    return peek().type == TokenType::END_OF_FILE;
}

bool Parser::check(TokenType type) const
{
    if (is_at_end())
        return false;
    return peek().type == type;
}

bool Parser::match(TokenType type)
{
    if (check(type))
    {
        advance();
        return true;
    }
    return false;
}

Token Parser::consume(TokenType type, const std::string &error_msg)
{
    if (check(type))
        return advance();
    throw std::runtime_error(
        "Parse error at line " + std::to_string(peek().line) + ", col " +
        std::to_string(peek().col) + ": " + error_msg +
        " (got token: " + token_type_name(peek().type) +
        " '" + peek().value + "')");
}

// ---- Parser entry point ----

std::unique_ptr<Program> Parser::parse_program()
{
    auto program = std::make_unique<Program>();

    while (!is_at_end())
    {
        if (check(TokenType::FUNC_DEF))
        {
            program->functions.push_back(parse_function_def());
        }
        else
        {
            throw std::runtime_error(
                "Unexpected token at line " +
                std::to_string(peek().line) +
                ": expected func-def, got " +
                token_type_name(peek().type));
        }
    }

    return program;
}

// ---- Function Definition ----
// func-def("name","arg",code-block{ stmts });

std::unique_ptr<FunctionDef> Parser::parse_function_def()
{
    consume(TokenType::FUNC_DEF, "Expected func-def");
    consume(TokenType::LPAREN, "Expected '(' after func-def");

    // func name (string literal)
    Token name_tok =
        consume(TokenType::STRING_LITERAL, "Expected function name string");
    std::string func_name = name_tok.value;
    consume(TokenType::COMMA, "Expected ',' after function name");

    // arg name (string literal)
    Token arg_tok =
        consume(TokenType::STRING_LITERAL, "Expected argument name string");
    std::string arg_name = arg_tok.value;
    consume(TokenType::COMMA, "Expected ',' after argument name");

    // code-block{ ... }
    consume(TokenType::CODE_BLOCK, "Expected code-block keyword");
    ASTPtr body = parse_block();

    consume(TokenType::RPAREN, "Expected ')' after code-block");
    match(TokenType::SEMICOLON); // optional semicolon

    return std::make_unique<FunctionDef>(func_name, arg_name, std::move(body));
}

// ---- Block ----
// { stmt; stmt; ... }

ASTPtr Parser::parse_block()
{
    consume(TokenType::LBRACE, "Expected '{'");
    std::vector<ASTPtr> statements;

    while (!check(TokenType::RBRACE) && !is_at_end())
    {
        statements.push_back(parse_statement());
        // Semicolons separate statements
        if (!check(TokenType::RBRACE))
        {
            match(TokenType::SEMICOLON);
        }
    }

    consume(TokenType::RBRACE, "Expected '}'");
    return std::make_unique<Block>(std::move(statements));
}

// ---- Statements ----

ASTPtr Parser::parse_statement()
{
    // Dispatch based on token type
    if (check(TokenType::LOCAL_VAR))
        return parse_local_var();
    if (check(TokenType::WHILE))
        return parse_while();
    if (check(TokenType::STDIO_READLINE))
        return parse_readline();
    if (check(TokenType::STDIO_WRITELINE))
        return parse_writeline();
    if (check(TokenType::IF))
        return parse_if();
    if (check(TokenType::LOOP_BREAK))
        return parse_loop_break();
    if (check(TokenType::LBRACE))
        return parse_block();
    if (check(TokenType::CODE_BLOCK))
    {
        advance(); // skip code-block keyword
        return parse_block();
    }

    throw std::runtime_error(
        "Unexpected token at line " +
        std::to_string(peek().line) +
        ": expected statement, got " +
        token_type_name(peek().type));
}

// local-var("name",expr);
ASTPtr Parser::parse_local_var()
{
    consume(TokenType::LOCAL_VAR, "Expected local-var");
    consume(TokenType::LPAREN, "Expected '(' after local-var");

    Token name_tok =
        consume(TokenType::STRING_LITERAL, "Expected variable name string");
    std::string var_name = name_tok.value;
    consume(TokenType::COMMA, "Expected ',' after variable name");

    ASTPtr init = parse_expression();
    consume(TokenType::RPAREN, "Expected ')' after local-var initializer");

    return std::make_unique<VariableDecl>(var_name, std::move(init));
}

// while(condition{ expr }, code-block{ stmts });
ASTPtr Parser::parse_while()
{
    consume(TokenType::WHILE, "Expected while");
    consume(TokenType::LPAREN, "Expected '(' after while");

    // condition{ expr }
    consume(TokenType::CONDITION, "Expected condition keyword");
    consume(TokenType::LBRACE, "Expected '{' after condition");
    ASTPtr cond_expr = parse_expression();
    consume(TokenType::RBRACE, "Expected '}' after condition expression");

    consume(TokenType::COMMA, "Expected ',' after condition");

    // code-block{ stmts }
    consume(TokenType::CODE_BLOCK, "Expected code-block keyword");
    ASTPtr body = parse_block();

    consume(TokenType::RPAREN, "Expected ')' after while");

    return std::make_unique<WhileLoop>(std::move(cond_expr), std::move(body));
}

// stdio-readline($var);
ASTPtr Parser::parse_readline()
{
    consume(TokenType::STDIO_READLINE, "Expected stdio-readline");
    consume(TokenType::LPAREN, "Expected '(' after stdio-readline");

    // $var
    consume(TokenType::DOLLAR, "Expected '$' before variable name");
    Token var_tok =
        consume(TokenType::IDENTIFIER, "Expected variable name after '$'");
    std::string var_name = var_tok.value;

    consume(TokenType::RPAREN, "Expected ')' after stdio-readline argument");

    return std::make_unique<ReadLineStmt>(var_name);
}

// stdio-writeline(expr);
ASTPtr Parser::parse_writeline()
{
    consume(TokenType::STDIO_WRITELINE, "Expected stdio-writeline");
    consume(TokenType::LPAREN, "Expected '(' after stdio-writeline");

    ASTPtr expr = parse_expression();

    consume(TokenType::RPAREN, "Expected ')' after stdio-writeline argument");

    return std::make_unique<WriteLineStmt>(std::move(expr));
}

// ---- Expressions ----

ASTPtr Parser::parse_expression()
{
    return parse_call();
}

// func-name( arg1, arg2, ... )  OR  $var  OR  "string"  OR  true/false
ASTPtr Parser::parse_call()
{
    // Check for primary expressions first
    if (check(TokenType::DOLLAR) || check(TokenType::STRING_LITERAL) ||
        check(TokenType::TRUE_LIT) || check(TokenType::FALSE_LIT) ||
        check(TokenType::BOOL_TRUE))
    {
        return parse_primary();
    }

    // Otherwise it could be an identifier or a function-name keyword
    auto is_func_name = [](TokenType t)
    {
        return t == TokenType::IDENTIFIER || t == TokenType::STR_UPPER ||
               t == TokenType::STR_EQUAL || t == TokenType::BOOL_NOT ||
               t == TokenType::BOOL_TRUE ||
               t == TokenType::STDIO_READLINE ||
               t == TokenType::STDIO_WRITELINE;
    };

    if (is_func_name(peek().type))
    {
        Token id = advance();

        // If followed by '(', it's a function call
        if (check(TokenType::LPAREN))
        {
            advance(); // consume '('
            std::string func_name = id.value;
            std::vector<ASTPtr> args;

            // Parse arguments until ')'
            if (!check(TokenType::RPAREN))
            {
                args.push_back(parse_expression());
                while (match(TokenType::COMMA))
                {
                    args.push_back(parse_expression());
                }
            }

            consume(TokenType::RPAREN,
                    "Expected ')' after function call arguments");

            return std::make_unique<CallExpr>(func_name, std::move(args));
        }

        // Standalone identifier/keyword (unexpected in current grammar)
        throw std::runtime_error(
            "Unexpected identifier '" + id.value + "' at line " +
            std::to_string(id.line));
    }

    throw std::runtime_error(
        "Expected expression at line " +
        std::to_string(peek().line) + ", got " +
        token_type_name(peek().type));
}

// if(condition{ expr }, code-block{ then }, code-block{ else });
ASTPtr Parser::parse_if()
{
    consume(TokenType::IF, "Expected if");
    consume(TokenType::LPAREN, "Expected '(' after if");

    // condition{ expr }
    consume(TokenType::CONDITION, "Expected condition keyword");
    consume(TokenType::LBRACE, "Expected '{' after condition");
    ASTPtr cond_expr = parse_expression();
    consume(TokenType::RBRACE, "Expected '}' after condition expression");

    consume(TokenType::COMMA, "Expected ',' after condition");

    // code-block{ then }
    consume(TokenType::CODE_BLOCK, "Expected code-block keyword for then-branch");
    ASTPtr then_block = parse_block();

    consume(TokenType::COMMA, "Expected ',' after then code-block");

    // code-block{ else }
    consume(TokenType::CODE_BLOCK, "Expected code-block keyword for else-branch");
    ASTPtr else_block = parse_block();

    consume(TokenType::RPAREN, "Expected ')' after if");

    return std::make_unique<IfStmt>(std::move(cond_expr), std::move(then_block),
                                    std::move(else_block));
}

// loop-break;
ASTPtr Parser::parse_loop_break()
{
    consume(TokenType::LOOP_BREAK, "Expected loop-break");
    return std::make_unique<LoopBreak>();
}

// Primary: $var | "string" | true | false
ASTPtr Parser::parse_primary()
{
    // $var
    if (match(TokenType::DOLLAR))
    {
        Token var_tok = consume(TokenType::IDENTIFIER,
                                "Expected variable name after '$'");
        return std::make_unique<VariableRef>(var_tok.value);
    }

    // "string"
    if (check(TokenType::STRING_LITERAL))
    {
        Token tok = advance();
        return std::make_unique<StringLiteral>(tok.value);
    }

    // true / false
    if (match(TokenType::TRUE_LIT))
        return std::make_unique<BoolLiteral>(true);
    if (match(TokenType::FALSE_LIT))
        return std::make_unique<BoolLiteral>(false);

    // bool-true (always returns true)
    if (match(TokenType::BOOL_TRUE))
        return std::make_unique<CallExpr>("bool-true", std::vector<ASTPtr>{});

    throw std::runtime_error(
        "Expected primary expression at line " +
        std::to_string(peek().line) + ", got " +
        token_type_name(peek().type));
}