#pragma once

#include "token.h"
#include <string>

class Lexer{
    private:
        const std::string source;
        size_t start = 0;
        size_t current = 0;
        int line = 1;

    public:
        Lexer(const std::string& source);
        Token nextToken();
    
    private:
        char advance();
        char peek() const;
        bool isAtEnd() const;
        void skipWhitespace();
        Token identifierToken();
        Token numberLiteral();
};