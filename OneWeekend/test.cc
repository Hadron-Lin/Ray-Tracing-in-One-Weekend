#include "vec3.h"
#include <iostream>

int main() {
    vec3 a(1, 2, 2);
    vec3 b(2, 3, 4);

    std::cout << a.unit() << '\n';
}