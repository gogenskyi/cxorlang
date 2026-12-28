#include <iostream>
#include "lib/src/cxor.h"

int main() {
    cxor::evaluate("int main(){"
                    "int num = 10;"
                    "if(num > 20)"
                    "{"
                    "num = 40;"
                    "}"
                    "}");
    return 0;
}
