#include "lexer.h"

Lexer::Lexer(const std::string& source):source(source){

}

Token Lexer::nextToken(){
    skipWhitespace();
    start = current;

    if(isAtEnd()){
        return Token(TokenType::END_OF_FILE, "", line, 0);
    }
    char c = advance();

    if(c == 'p'){
        return identifierToken();
    }
    return Token(TokenType::UNKNOWN, std::string(1,c), line, 0);
}

char Lexer::advance(){return '\0';}
char Lexer::peek()const{return '\0';}
bool Lexer::isAtEnd()const{return true;}
void Lexer::skipWhitespace(){}
Token Lexer::identifierToken(){
    return Token(TokenType::KW_PATTERN, "pattern", line, 0);
}
Token Lexer::numberLiteral(){return Token();}