//
// Created by Mykola on 25.12.2026.
//

#ifndef CXOR_TOKENS_H
#define CXOR_TOKENS_H
#include <any>
#include <string>
#include <variant>

struct TOKEN {
    virtual ~TOKEN() = default;
};

struct BEGIN : TOKEN {
    static constexpr char symbol = '{';
};
struct END : TOKEN {
    static constexpr char symbol = '}';
};

struct LPAR : TOKEN {
    static constexpr char symbol = '(';
};
struct RPAR : TOKEN {
    static  constexpr char symbol = ')';
};

namespace KEYWORD {
    struct IF : TOKEN{
        static constexpr std::string_view keyword = "if";
    };
    struct ELSE : TOKEN {
        static constexpr std::string_view keyword = "else";
    };
    struct FUNCTION : TOKEN {
        static constexpr std::string_view keyword = "function";
    };
    struct RETURN : TOKEN {
        static constexpr std::string_view keyword = "return";
    };
    struct FOR : TOKEN {
        static constexpr std::string_view keyword = "for";
    };
}
namespace LITERAL {
    struct NUMBER {
        using number_type = std::variant<int,double,float,short,long long>;
        number_type value;
        NUMBER (const number_type &value) {
            this->value = value;
        }
    };
}
struct SEMICOLON : TOKEN {
    static constexpr char symbol = ';';
};
struct IDENTIFIER : TOKEN {
    std::any value;
    explicit IDENTIFIER(std::string &value) {
        this->value = value;
    }
    explicit IDENTIFIER(std::string_view &value) {
        this->value = value;
    }
};

using Token = std::variant<
        TOKEN,
        LPAR,
        RPAR,
        KEYWORD::ELSE,
        KEYWORD::IF,
        KEYWORD::FUNCTION,
        KEYWORD::FOR,
        KEYWORD::RETURN,
        SEMICOLON,
        IDENTIFIER,
        BEGIN,
        END,
        LITERAL::NUMBER
>;


#endif //CXOR_TOKENS_H
