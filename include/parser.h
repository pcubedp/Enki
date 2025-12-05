#pragma once

#include <memory>
#include <vector>

#include "lexer.h"
#include "ast.h"

class Parser{
public:
    explicit Parser(Lexer& lexer);                              //basically explicit keyword is used on constructors to avoid implicit type 
                                                                //conversions down the line, which can cause bugs, I suppose it is a good 
    std::vector<std::unique_ptr<Stmt>> parse();                 //practice in compiler related stuffs and in single-argument constructors in 
                                                                //general given what I found.
private:
    Lexer& lexer;
    Token current;

    void advance();                                             //std::vector<std::unique_ptr<Stmt>>, this is basically our complete return type
    bool match(TokenType type);                                 //for the parser, which is a dynamic array of smart pointers, pointing to Stmt,
                                                                //which were defined using the <memory> header, each Stmt is a base class  
    void consume(TokenType type, const std::string& message);   //for individual nodes like PatternDef, SizeStmt and more.
    std::unique_ptr<PatternDef> patternDecl();
    std::unique_ptr<SizeStmt> sizeStmt();


};
