//
// Created by Mykola on 25.12.2026.
//

#ifndef CXOR_TOKENS_H
#define CXOR_TOKENS_H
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
        static constexpr std::string_view keyword = "func";
    };
    struct RETURN : TOKEN {
        static constexpr std::string_view keyword = "return";
    };
    struct FOR : TOKEN {
        static constexpr std::string_view keyword = "for";
    };
}

namespace LITERAL {
    struct NUMBER : TOKEN {
        using number_type = std::variant<int,short,long long>;
        number_type value;
        explicit NUMBER(const number_type &value) {
            this->value = value;
        }
    };
    struct FLOAT : TOKEN {
        using float_type = std::variant<float,double,long double>;
        float_type value;
        explicit FLOAT(const float_type &value) {
            this->value = value;
        }
    };
}
struct SEMICOLON : TOKEN {
    static constexpr char symbol = ';';
};
struct IDENTIFIER : TOKEN {
    std::string value;
    explicit IDENTIFIER(const std::string &value) {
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
        LITERAL::NUMBER,
        LITERAL::FLOAT
>;


#endif //CXOR_TOKENS_H
