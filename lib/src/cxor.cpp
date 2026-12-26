//
// Created by Mykola on 25.12.2026.
//

#include "cxor.h"

#include "lexer.h"

void cxor::evaluate(const std::string_view code) {
    lexer::Tokenize(code);
}
