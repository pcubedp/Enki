#include "parser.h"

Parser::Parser(Lexer& lexer)
    : lexer(lexer){
        advance();                      //load first token
}

void Parser::advance() {
    current = lexer.nextToken();
    current.print(); 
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
    while(current.type != TokenType::END_OF_FILE){
        statements.push_back(patternDecl());
    }
    return statements;                                                   
}


std::unique_ptr<PatternDef> Parser::patternDecl(){                          // patternDecl -> "pattern" IDENT  "{"  sizeStmt "}"
    consume(TokenType::KW_PATTERN, "Expected 'pattern' at start of pattern declaration");

    if(current.type != TokenType::IDENT){
        throw std::runtime_error("Expected pattern name after 'pattern'.");
    }
    std::string name = current.lexeme;
    advance();                                      //consume IDENT

    consume(TokenType::LBRACE, "Expected '{' after pattern name.");

    std::vector<std::unique_ptr<Stmt>> body;
    body.push_back(sizeStmt());                                             //for now, exactly one line statement
    
    consume(TokenType::RBRACE, "Expected '}' after pattern body.");

    return std::make_unique<PatternDef>(std::move(name), std::move(body));
}


std::unique_ptr<SizeStmt> Parser::sizeStmt(){                               // sizeStmt -> "size" INT_LITERAL "x" INT_LITERAL ";"
    consume(TokenType::KW_SIZE, "Expected 'size' at start of size statement.");

    if(current.type != TokenType::INT_LITERAL){                             //just considering for int_literal token right now
        throw std::runtime_error("Expected width after 'size'.");
    }
    int width = std::stoi(current.lexeme);
    advance();

    consume(TokenType::SYMBOL_X, "Expected 'x' between width and height.");

    if(current.type != TokenType::INT_LITERAL){
        throw std::runtime_error("Expected height after 'size'.");
    }
    int height = std::stoi(current.lexeme);
    advance();

    consume(TokenType::SEMICOLON, "Expected ';' after size statement.");

    return std::make_unique<SizeStmt>(width, height);
}