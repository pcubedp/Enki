# Enki  

A tiny domain-specific language(DSL) for describing geometric patterns and turning them into SVG images.


Enki grew out of two threads I kept coming back to: learning how compilers really work (beyond textbooks), and a personal fascination with grids, symmetry, and simple generative visuals. I wanted something small enough to build end-to-end, but with a domain that feels natural for a language of its own. Enki is a narrow DSL: you define patterns, apply basic transforms, and generate SVG. It exists mainly as a way for me to explore language design and compiler structure in a concrete, visual setting.  

Goal 1: Lexer, Recursive-descent parser, basic AST Patterns decls, and the sizeStmt statements. DONE

Goal 2: design proper semantic models for convenience, need to learn SVG structure/semantics and mapping to SVG coordinates, need to figure out the code generation at least for Grid.