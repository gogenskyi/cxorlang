//
// Created by Mykola on 25.12.2026.
//
#include <sstream>
#include <variant>
#include <type_traits>

#include "utils/helpers.h"
#include "lexer.h"

template<typename T>
static Token make_token(T& token) {
    using U = std::remove_cv_t<T>;

    if constexpr (std::is_same_v<U, char>) {
        if (token == BEGIN::symbol) return BEGIN{};
        if (token == END::symbol) return END{};
        if (token == LPAR::symbol) return LPAR{};
        if (token == RPAR::symbol) return RPAR{};
        if (token == SEMICOLON::symbol) return SEMICOLON{};
    }
    else if constexpr (std::is_same_v<U, std::string_view> || std::is_same_v<U,std::string>) {
        if (isNumber(token)) {
            return LITERAL::NUMBER(std::stoi(token));
        }
        if (token == KEYWORD::IF::keyword) return KEYWORD::IF{};
        if (token == KEYWORD::ELSE::keyword) return KEYWORD::ELSE{};
        if (token == KEYWORD::FOR::keyword) return KEYWORD::FOR{};
        if (token == KEYWORD::RETURN::keyword) return KEYWORD::RETURN{};
        if (token == KEYWORD::FUNCTION::keyword) return KEYWORD::FUNCTION{};

        return IDENTIFIER(token);
    }

    throw std::invalid_argument("Unknown token type or value");
}

void lexer::Tokenize(const std::string &code) {
    std::string word;
    for (auto i = 0;i < code.size();++i) {
        if (code[i] == ' ' ||
            code[i] == '\n' ||
            code[i] == '\t' ||
            (code[i] == LPAR::symbol ||
            code[i] == RPAR::symbol ||
            code[i] == BEGIN::symbol ||
            code[i] == END::symbol ||
            code[i] == SEMICOLON::symbol) && !word.empty()) {
                tokens.push_back(make_token(word));
                word.clear();
        }
        if (code[i] == LPAR::symbol ||
            code[i] == RPAR::symbol ||
            code[i] == BEGIN::symbol ||
            code[i] == END::symbol ||
            code[i] == SEMICOLON::symbol) {
                tokens.push_back(make_token(code[i]));
                continue;
                }
        if (code[i] != ' ' &&
            code[i] != '\t' &&
            code[i] != '\n' &&
            code[i] != '\0')
            word += code[i];

    }
}
