#include "vec3.h"
#include "ray.h"
#include "sphere.h"
#include "hittable.h"

#include <iostream>
#include <memory>

using std::make_shared;
using std::shared_ptr;

int main() {
    auto double_ptr = make_shared<double>(0.37);
    std::cout << *double_ptr << '\n';
}