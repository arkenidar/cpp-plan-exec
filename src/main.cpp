#include "lexer.hpp"
#include "parser.hpp"
#include "executor.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

static std::string read_file(const std::string &path)
{
    std::ifstream file(path);
    if (!file.is_open())
    {
        throw std::runtime_error("Could not open file: " + path);
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        std::cerr << "Usage: " << argv[0] << " <source.dsl>" << std::endl;
        return 1;
    }

    try
    {
        std::string source = read_file(argv[1]);

        // Lex
        Lexer lexer(source);
        auto tokens = lexer.tokenize();

        // Parse
        Parser parser(tokens);
        auto program = parser.parse_program();

        // Execute
        Environment env;
        program->evaluate(env);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}