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


namespace SEPARATOR {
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
    struct STRINGMARK : TOKEN {
        static  constexpr char symbol = '\"';
    };
    struct CHARMARK : TOKEN {
        static  constexpr char symbol = '\'';
    };
    struct SEMICOLON : TOKEN {
        static constexpr char symbol = ';';
    };
}


namespace KEYWORD {
    namespace TYPE {
        struct VOID : TOKEN {
            static constexpr std::string_view keyword = "void";
        };
        struct INT : TOKEN {
            static constexpr std::string_view keyword = "int";
        };
        struct DOUBLE : TOKEN {
            static constexpr std::string_view keyword = "double";
        };
        struct FLOAT : TOKEN {
            static constexpr std::string_view keyword = "float";
        };
        struct LONG : TOKEN {
            static constexpr std::string_view keyword = "long";
        };
        struct STRING : TOKEN {
            static constexpr std::string_view keyword = "string";
        };
        struct CHAR : TOKEN {
            static constexpr std::string_view keyword = "char";
        };
        struct BINARY : TOKEN {
            static constexpr std::string_view keyword = "binary";
        };
        struct SHORT : TOKEN {
            static constexpr std::string_view keyword = "short";
        };
    }
        struct DOUBLE : TOKEN {
            static constexpr std::string_view keyword = "double";
        };
    struct IF : TOKEN{
        static constexpr std::string_view keyword = "if";
    };
    struct ELSE : TOKEN {
        static constexpr std::string_view keyword = "else";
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

namespace OPERATOR {
    struct PLUS {
        static constexpr std::string_view symbol = "+";
    };
    struct MINUS {
        static constexpr std::string_view symbol = "-";
    };
    struct ASSIGNMENT {
        static constexpr std::string_view symbol = "=";
    };
    struct MULTIPLY {
        static constexpr std::string_view symbol = "*";
    };
    struct DIVISION {
        static constexpr std::string_view symbol = "/";
    };
    struct EQUAL {
        static constexpr std::string_view symbol = "==";
    };
    struct NOTEQUAL {
        static constexpr std::string_view symbol = "!=";
    };
    struct GREATER {
        static constexpr std::string_view symbol = ">";
    };
    struct LESS {
        static constexpr std::string_view symbol = "<";
    };
    struct LESSEQUAL {
        static constexpr std::string_view symbol = "<=";
    };
    struct GREATEREQUAL {
        static constexpr std::string_view symbol = ">=";
    };

}

struct IDENTIFIER : TOKEN {
    std::string value;
    explicit IDENTIFIER(const std::string &value) {
        this->value = value;
    }
};

using Token = std::variant<
        SEPARATOR::LPAR,
        SEPARATOR::RPAR,
        SEPARATOR::BEGIN,
        SEPARATOR::END,
        SEPARATOR::CHARMARK,
        SEPARATOR::STRINGMARK,
        SEPARATOR::SEMICOLON,
        OPERATOR::ASSIGNMENT,
        OPERATOR::DIVISION,
        OPERATOR::EQUAL,
        OPERATOR::GREATER,
        OPERATOR::GREATEREQUAL,
        OPERATOR::LESS,
        OPERATOR::LESSEQUAL,
        OPERATOR::MINUS,
        OPERATOR::MULTIPLY,
        OPERATOR::NOTEQUAL,
        OPERATOR::PLUS,
        KEYWORD::ELSE,
        KEYWORD::IF,
        KEYWORD::FOR,
        KEYWORD::RETURN,
        KEYWORD::TYPE::VOID,
        KEYWORD::TYPE::FLOAT,
        KEYWORD::TYPE::BINARY,
        KEYWORD::TYPE::CHAR,
        KEYWORD::TYPE::DOUBLE,
        KEYWORD::TYPE::INT,
        KEYWORD::TYPE::LONG,
        KEYWORD::TYPE::SHORT,
        KEYWORD::TYPE::STRING,
        LITERAL::NUMBER,
        LITERAL::FLOAT,
        IDENTIFIER
>;


#endif //CXOR_TOKENS_H
