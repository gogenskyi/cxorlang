//
// Created by Mykola on 25.12.2026.
//

#ifndef CXOR_CXOR_LIB_H
#define CXOR_CXOR_LIB_H
#include <string_view>
#include <vector>

#include "Tokens.h"

class cxor {
public:
    inline static std::vector<Token> tokens = {};
    static void evaluate(const std::string &code);

};

#endif //CXOR_CXOR_LIB_H
