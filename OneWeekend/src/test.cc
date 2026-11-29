#include "vec3.h"
#include "ray.h"

#include <iostream>

int main() {
    point3 o(0, 0, 0);
    vec3 dir(2, 1, 3);
    ray a = ray(o, dir);
    std::cout << a.at(12) << '\n';

}