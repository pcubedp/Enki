#include "lexer.h"
#include <cctype>
#include <string>

Lexer::Lexer(const std::string& source):source(source){                 //all conversion for readable format gets done in main, so lexer directly gets the lexer readable string

}

Token Lexer::nextToken(){                                               //overall using index based scanning rather than pointer based, 
    skipWhitespace();                                                   //just more comfortable with that right now(thanks to crafting interpreters :D), will rationale later on both options
    start = current;                                                    //gotta get this running first

    if(isAtEnd()){
        return Token(TokenType::END_OF_FILE, "", line, 0);                 
    }
    char c = advance();                                                 //return current char (store in c for tokenizing) and current++

    if(isalpha(c)){
        return identifierToken();
    }

    switch(c){
        case '{': return Token(TokenType::LBRACE, "{", line, static_cast<int>(start));
        case '}': return Token(TokenType::RBRACE, "}", line, static_cast<int>(start));
        case ';': return Token(TokenType::SEMICOLON, ";", line, static_cast<int>(start));
        case 'x': return Token(TokenType::SYMBOL_X, "x", line, static_cast<int>(start));
    }

    if(isdigit(c)){
        return numberLiteral();                                         
    }

    return Token(TokenType::UNKNOWN, std::string(1,c), line, static_cast<int>(start));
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
                                                                        //or ofcourse if EOF
    while(!isAtEnd() && (isalpha(peek()) || isdigit(peek()))) {         
        advance();
    }

    
    std::string text = source.substr(start, current - start); 
    if(text == "pattern"){
        return Token(TokenType::KW_PATTERN, text, line, static_cast<int>(start));
    }
    return Token(TokenType::IDENT, text, line, start);
}

Token Lexer::numberLiteral(){
    while (!isAtEnd() && isdigit(peek())) {
        advance();
    }
    std::string text = source.substr(start, current - start);
    return Token(TokenType::INT_LITERAL, text, line, static_cast<int>(start));
}
