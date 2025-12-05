#pragma once
#include <memory>
#include <string>
#include <vector>

struct Stmt{                        //base class for statements + virtual destructor for safe deletion, pointers are wild, had quite a journey learning this
    virtual ~Stmt() = default;      // I believe LLVM guide explained this really well
};

                                    //going for a style like: pattern grid{...}
struct PatternDef: Stmt{
    std::string name;
    std::vector<std::unique_ptr<Stmt>> body;

    PatternDef(std::string n, std::vector<std::unique_ptr<Stmt>> b)
        : name(std::move(n)), body(std::move(b)) {}
};

struct SizeStmt: Stmt{
    int width, height;

    SizeStmt(int w, int h): width(w), height(h) {}
};