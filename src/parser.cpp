#include "parser.h"

Parser::Parser(Lexer& lexer)
    : lexer(lexer){
        advance();                      //load first token
}

void Parser::advance() {
    current = lexer.nextToken();
}

bool Parser::match(TokenType type){                                         //WE have advance() which is basically peek + current++,  this current is 
    if(current.type == type){                                               //different from the one in lexer, here it isn't holding any index 
        advance();                                                          //value but since its type is Token, it is directly carrying the full token
                                                                            //object value which gets assigned to it.
        return true;
    }                                                                       //. match(TokenType type) is basically used for the checking its basically 
    return false;                                                           //conditional advance() I suppose, where if the type is same then its flagged true
}                                                                           //and can be consumed

void Parser::consume(TokenType type, const std::string& message){
    if(current.type == type){
        advance();
        return;
    }
    throw std::runtime_error("Parse error: " + message);
}

std::vector<std::unique_ptr<Stmt>> Parser::parse(){
    std::vector<std::unique_ptr<Stmt>> statements;                          //Could have returned a single PatternDef, but using a vector
                                                                            //here provides me the support for multiple constructs later at once.
    return statements;                                                   
}

std::unique_ptr<PatternDef> Parser::patternDecl(){
    return nullptr;
}

std::unique_ptr<SizeStmt> Parser::sizeStmt(){
    return nullptr;
}