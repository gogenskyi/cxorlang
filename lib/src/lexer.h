//
// Created by Mykola on 25.12.2026.
//
/*
    fn main(){

        return 0;
    }


*/
#ifndef CXOR_LEXER_H
#define CXOR_LEXER_H
#include <vector>
#include <variant>
#include "Tokens.h"

class lexer {
    inline static std::vector<Token> tokens = {};
public:
    static void Tokenize(const std::string &code);
};


#endif //CXOR_LEXER_H
