//
// Created by Mykola on 25.12.2026.
//

#include "lexer.h"
#include <sstream>
#include <variant>
#include <type_traits>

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
        if (token == KEYWORD::IF::keyword) return KEYWORD::IF{};
        if (token == KEYWORD::ELSE::keyword) return KEYWORD::ELSE{};
        if (token == KEYWORD::FUNCTION::keyword) return KEYWORD::FUNCTION{};

        return IDENTIFIER(token);
    }

    throw std::invalid_argument("Unknown token type or value");
}

void lexer::Tokenize(const std::string &code) {
    std::istringstream iss(code);
    std::string word;
    while (iss >> word) {
        if (word.contains(LPAR::symbol) && word.contains(RPAR::symbol)) {
            std::string subword;
            for (const auto &el : word + '\0') {
                if (el == LPAR::symbol || el == RPAR::symbol || el == BEGIN::symbol || el == END::symbol || el == '\0') {
                    if (subword.size() != 1) {
                        tokens.push_back(make_token(subword));
                        subword.clear();
                    }
                    else {
                        tokens.push_back(make_token(subword.front()));
                        subword.clear();
                    }
                }
                subword += el;
            }
        }
        else
            tokens.push_back(make_token(word));
    }
}
