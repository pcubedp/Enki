#include "lexer.h"
#include "parser.h"
#include <iostream>
#include <fstream>
#include <sstream>

std::string readFile(const std::string& path);

int main(int argc, char* argv[]){                              //only accepting 1 source file to read currently, let's see if I explore multi-file stuff later
    if(argc != 2){                                             //No REPL either for now :')
        std::cerr << "Usage: enki <script>\n";
        return 1;
    }

    std::string source = readFile(argv[1]);                    
    Lexer lexer(source);
    Parser parser(lexer);

    auto statements = parser.parse();

    std::cout << "Parsed: " << statements.size() << "top-level statements\n";

    return 0;
}

std::string readFile(const std::string& path){
    std::ifstream file(path);                                  //when file goes out of scope, it auto‑closes, and in case of failure there is cerr
    if(!file.is_open()){
        std::cerr << "Could not open file: " << path << "\n";
        exit(1);
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}