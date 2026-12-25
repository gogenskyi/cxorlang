//
// Created by Mykola on 25.12.2026.
//

#include "lexer.h"

#include <variant>

static bool isTokenSymbol(const char &sym) {
    switch (sym) {
        default:
            return true;
        case ' ':
        case '\n':
        case '\t':
            return false;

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
    for (auto &el : code) {
        if (!isTokenSymbol(el)) {
            tokens.push_back(make_token(word));
        }
        word.push_back(el);
    }
}
