#include "lexer.h"
#include <iostream>
#include <fstream>
#include <sstream>

std::string readFile(const std::string& path);

int main(int argc, char* argv[]){
    if(argc != 2){
        std::cerr << "Usage: enki <script>\n";
        return 1;
    }

    std::string source = readFile(argv[1]);
    Lexer lexer(source);

    Token token;
    do{
        token = lexer.nextToken();
        token.print();
    }while (token.type != TokenType::END_OF_FILE);

    return 0;
}

std::string readFile(const std::string& path){
    std::ifstream file(path);
    if(!file.is_open()){
        std::cerr << "Could not open file: " << path << "\n";
        exit(1);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}