#include "grid_builder.h"

Grid buildGridFrom(const PatternDef& pattern){                                  //Building a grid from the statements inside of PatternDef
                                                                                //and currently just looking for SizeStmt i.e width and height
    Grid g{0,0};                                                                //if sizeStmt is not found, the grid stays 0x0
    for(const auto& inner : pattern.body){
        if(auto* size = dynamic_cast<SizeStmt*>(inner.get())){
            g.width = size->width;
            g.height = size->height;
        }
    }
    return g;
}

