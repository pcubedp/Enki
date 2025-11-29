#include "lexer.h"
#include <cctype>
#include <string>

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

char Lexer::advance(){
    if(isAtEnd()) return '\0';
    return source[current++];
}
char Lexer::peek()const{
    if(isAtEnd()) return '\0';
    return source[current];
}

bool Lexer::isAtEnd()const{
    return current >= source.length();
}

void Lexer::skipWhitespace(){
    while(!isAtEnd()){
        char c = peek();
        if(c == ' ' || c == '\r' || c == '\t'){
            advance();
        }else if(c == '\n'){
            line++;
            advance();
        }else{
            break;
        }
    }
}

Token Lexer::identifierToken(){
    //for scanning until non-letter or digit is encountered
    while(!isAtEnd() && isalpha(peek()) || isdigit(peek())) {
        advance();
    }

    
    std::string text = source.substr(start, current - start); 
    if(text == "pattern"){
        return Token(TokenType::KW_PATTERN, text, line, start);
    }
    return Token(TokenType::IDENT, text, line, start);
}
