//
// Created by Mykola on 25.12.2026.
//

#include "lexer.h"

#include <variant>

static bool isSpaceSymbol(const char &sym) {
    switch (sym) {
        default:
            return false;
        case ' ':
        case '\n':
        case '\t':
            return true;

    }

}
static Token make_token(std::string &token) {
    if (token == "{") {
        return BEGIN();
    }
    if (token == "}") {
        return END();
    }
    if (token == ";") {
        return SEMICOLON();
    }
    if (token == "if") {
        return KEYWORD::IF();
    }
    if (token == "else")
        return KEYWORD::ELSE();
    return IDENTIFIER(token);
}

void lexer::Tokenize(const std::string_view code) {
    std::string word;
    for (auto i = 0; i <= code.size();++i) {
        if (isSpaceSymbol(code[i])) {
            if (!word.empty()) {
                naxyi:
                tokens.push_back(make_token(word));
                word.clear();
            }
            continue;
        }
        if (i == code.size()) {
            goto naxyi;
        }
        word.push_back(code[i]);
    }
}
