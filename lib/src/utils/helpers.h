//
// Created by Mykola on 27.12.2026.
//

#ifndef CXOR_HELPERS_H
#define CXOR_HELPERS_H
#include <string>

inline bool isNumber(const std::string &line) {
    try {
        size_t pos;
        std::stol(line, &pos);
        return pos == line.size();
    } catch (...) {
        return false;
    }
}
inline bool isFloat(const std::string &line) {
    if (line.contains(',') || line.contains('.')) {
        try {
            size_t pos;
            std::stod(line, &pos);
            return pos == line.size();
        } catch (...) {
            return false;
        }
    }
    return false;
}

#endif //CXOR_HELPERS_H
