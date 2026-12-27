//
// Created by Mykola on 27.12.2026.
//

#ifndef CXOR_HELPERS_H
#define CXOR_HELPERS_H
#include <string>

inline bool isNumber(const std::string &line) {
    try {
        size_t pos;
        std::stod(line, &pos);
        return pos == line.size();
    } catch (...) {
        return false;
    }
}
// old method
// void lexer::Tokenize(const std::string &code) {
//     std::istringstream iss(code);
//     std::string word;
//     while (iss >> word) {
//         if (word.contains(LPAR::symbol) && word.contains(RPAR::symbol)) {
//             std::string subword;
//             for (const auto &el : word + '\0') {
//                 if (el == LPAR::symbol || el == RPAR::symbol || el == BEGIN::symbol || el == END::symbol || el == '\0') {
//                     if (subword.size() != 1) {
//                         tokens.push_back(make_token(subword));
//                         subword.clear();
//                     }
//                     else {
//                         tokens.push_back(make_token(subword.front()));
//                         subword.clear();
//                     }
//                 }
//                 subword += el;
//             }
//         }
//         else
//             tokens.push_back(make_token(word));
//     }
// }
//
#endif //CXOR_HELPERS_H
