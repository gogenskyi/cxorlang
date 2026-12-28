//
// Created by Mykola on 25.12.2026.
//
#include <sstream>
#include <variant>
#include <type_traits>

#include "utils/helpers.h"
#include "lexer.h"
#include "cxor.h"
#include <ranges>

template<typename T>
static Token make_token(T& token) {
    using U = std::remove_cv_t<T>;

    if constexpr (std::is_same_v<U, char>) {
        if (token == SEPARATOR::BEGIN::symbol) return SEPARATOR::BEGIN{};
        if (token == SEPARATOR::STRINGMARK::symbol) return SEPARATOR::STRINGMARK{};
        if (token == SEPARATOR::CHARMARK::symbol) return SEPARATOR::CHARMARK{};
        if (token == SEPARATOR::END::symbol) return SEPARATOR::END{};
        if (token == SEPARATOR::LPAR::symbol) return SEPARATOR::LPAR{};
        if (token == SEPARATOR::RPAR::symbol) return SEPARATOR::RPAR{};
        if (token == SEPARATOR::SEMICOLON::symbol) return SEPARATOR::SEMICOLON{};
    }

    // everything except separators here
    else if constexpr (std::is_same_v<U, std::string_view> || std::is_same_v<U,std::string>) {
        if (isNumber(token)) return LITERAL::NUMBER(std::stol(token));
        if (isFloat(token)) return LITERAL::FLOAT(std::stod(token));
        if (token == OPERATOR::ASSIGNMENT::symbol) return OPERATOR::ASSIGNMENT{};
        if (token == OPERATOR::DIVISION::symbol) return OPERATOR::DIVISION{};
        if (token == OPERATOR::EQUAL::symbol) return OPERATOR::EQUAL{};
        if (token == OPERATOR::GREATER::symbol) return OPERATOR::GREATER{};
        if (token == OPERATOR::GREATEREQUAL::symbol) return OPERATOR::GREATEREQUAL{};
        if (token == OPERATOR::LESS::symbol) return OPERATOR::LESS{};
        if (token == OPERATOR::LESSEQUAL::symbol) return OPERATOR::LESSEQUAL{};
        if (token == OPERATOR::MINUS::symbol) return OPERATOR::MINUS{};
        if (token == OPERATOR::MULTIPLY::symbol) return OPERATOR::MULTIPLY{};
        if (token == OPERATOR::NOTEQUAL::symbol) return OPERATOR::NOTEQUAL{};
        if (token == OPERATOR::PLUS::symbol) return OPERATOR::PLUS{};
        if (token == KEYWORD::IF::keyword) return KEYWORD::IF{};
        if (token == KEYWORD::TYPE::FLOAT::keyword) return KEYWORD::TYPE::FLOAT{};
        if (token == KEYWORD::TYPE::DOUBLE::keyword) return KEYWORD::TYPE::DOUBLE{};
        if (token == KEYWORD::TYPE::INT::keyword) return KEYWORD::TYPE::INT{};
        if (token == KEYWORD::TYPE::BINARY::keyword) return KEYWORD::TYPE::BINARY{};
        if (token == KEYWORD::TYPE::LONG::keyword) return KEYWORD::TYPE::LONG{};
        if (token == KEYWORD::TYPE::SHORT::keyword) return KEYWORD::TYPE::SHORT{};
        if (token == KEYWORD::TYPE::STRING::keyword) return KEYWORD::TYPE::STRING{};
        if (token == KEYWORD::TYPE::CHAR::keyword) return KEYWORD::TYPE::CHAR{};
        if (token == KEYWORD::ELSE::keyword) return KEYWORD::ELSE{};
        if (token == KEYWORD::FOR::keyword) return KEYWORD::FOR{};
        if (token == KEYWORD::RETURN::keyword) return KEYWORD::RETURN{};
        if (token == KEYWORD::TYPE::VOID::keyword) return KEYWORD::TYPE::VOID{};

        return IDENTIFIER(token);
    }

    throw std::invalid_argument("Unknown token type or value");
}

void lexer::Tokenize(const std::string &code) {
    std::string word;
    for (auto i = 0;i < code.size();++i) {
        switch (code[i]) {
            case ' ':
            case '\n':
            case '\t':
                if (!word.empty()) {
                    cxor::tokens.push_back(make_token(word));
                    word.clear();
                }
                break;

            case SEPARATOR::LPAR::symbol:
            case SEPARATOR::RPAR::symbol:
            case SEPARATOR::BEGIN::symbol:
            case SEPARATOR::END::symbol:
            case SEPARATOR::SEMICOLON::symbol:
                if (!word.empty()) {
                    cxor::tokens.push_back(make_token(word));
                    word.clear();
                }

                cxor::tokens.push_back(make_token(code[i]));
                break;
            case '\0':
                break;

            default:
                if (code[i] != '=')
                    word += code[i];
                break;
        }
        if (code[i] == '=' && code[i + 1] == '=') {
            i++;
            if (!word.empty())
                cxor::tokens.push_back(make_token(word));
            cxor::tokens.push_back(make_token("=="));
            word.clear();
        }
        else if (code[i] == '=' && code[i + 1] != '=') {
            if (word.size() > 1)
                cxor::tokens.push_back(make_token(word));
            std::string assignment = "=";
            cxor::tokens.push_back(make_token(assignment));
            word.clear();
        }
        else if (word == "+" ||
                 word == "-" ||
                 word == "/" ||
                 word == "*" ||
                 word == "<" ||
                 word == ">" ||
                 word == ">=" ||
                 word == "<=" ||
                 word == "!=") {
            cxor::tokens.push_back(make_token(word));
            word.clear();
        }
    }
}
