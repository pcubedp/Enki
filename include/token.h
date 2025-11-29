#pragma once

#include <string>
#include <iostream>

enum class TokenType{
    KW_PATTERN,
    KW_TRANSFORM,
    KW_GENERATE,
    KW_SIZE,
    KW_SHAPE,
    KW_COLOR,
    KW_ROTATE,
    KW_SCALE,

    LBRACE,
    RBRACE,
    SEMICOLON,
    SYMBOL_X,

    IDENT,
    INT_LITERAL,
    FLOAT_LITERAL,

    END_OF_FILE,
    UNKNOWN
};

struct Token{
    TokenType type;
    std::string lexeme;
    int line;
    int column;

    int int_value;
    double float_value;

    Token(TokenType t = TokenType::UNKNOWN, const std::string& lex = "", int l = 0, int c = 0)
    :type(t), lexeme(lex), line(l), column(c), int_value(0), float_value(0.0) {}

    void print() const{
        std::cout << "Token(" << static_cast<int>(type) << ", \"" << lexeme << "\", "
                  << line << ":" << column << ")\n";
    }
};