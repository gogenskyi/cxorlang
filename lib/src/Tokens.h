//
// Created by Mykola on 25.12.2026.
//

#ifndef CXOR_TOKENS_H
#define CXOR_TOKENS_H
#include <any>
#include <string>

struct TOKEN {
protected:
    std::any value;
};


struct BEGIN : TOKEN {};
struct END : TOKEN {};
namespace KEYWORD {
    struct IF : TOKEN{
        std::string keyword = "if";
    };
    struct ELSE : TOKEN {
        std::string keyword = "else";
    };
}
struct LITERAL : TOKEN {};
struct SEMICOLON : TOKEN {};
struct IDENTIFIER : TOKEN {
    explicit IDENTIFIER(std::string &value) {
        this->value = value;
    }
};

using Token = std::variant<
        TOKEN,
        KEYWORD::ELSE,
        KEYWORD::IF,
        SEMICOLON,
        IDENTIFIER,
        BEGIN,
        END,
        LITERAL
>;


#endif //CXOR_TOKENS_H
