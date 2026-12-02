#include "color.h"
#include "vec3.h"
#include "ray.h"

#include <iostream>

double hit_sphere(const point3& center, double radius, const ray& r) {
    vec3 oc = r.origin() - center;
    auto a = r.direction().norm2();
    auto half_b = dot(oc, r.direction());
    auto c = oc.norm2() - radius * radius;
    auto discriminant = half_b * half_b - a * c;
    if (discriminant < 0) {
        return -1.0;
    } else {
        return (-half_b - std::sqrt(discriminant)) / a;
    }
}



// 光线追踪的核心函数, 计算光线r(即光线追踪发出的那条光线)返回的颜色
color ray_color(const ray& r) {
    auto t = hit_sphere(point3(0, 0, -1), 0.5, r);
    if (t > 0) {
        vec3 normal = (r.at(t) - point3(0, 0, -1)).unit();
        return 0.5 * color(normal.x() + 1, normal.y() + 1, normal.z() + 1);
    }
    vec3 unit_direction = r.direction().unit();
    auto a = 0.5 * (unit_direction.y() + 1.0);
    return color(1.0, 1.0, 1.0) * (1.0 - a) + color(0.5, 0.7, 1.0) * a;
}


int main() {

    // image
    auto aspect_ratio = 16.0 / 9.0;
    int image_width = 256;

    int image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    auto focal_length = 1.0; // 焦距真实物理距离
    auto viewport_height = 2.0; // 视口高度真实物理距离
    // 视口宽度真实物理距离
    auto viewport_width = viewport_height * (double(image_width)/image_height);
    auto camera_center = point3(0, 0, 0);

    auto viewport_u = vec3(viewport_width, 0, 0); // 宽度向量
    auto viewport_v = vec3(0, -viewport_height, 0); // 高度向量

    // 每个像素的真实物理宽度和高度
    auto pixel_delta_u = viewport_u / image_width;
    auto pixel_delta_v = viewport_v / image_height;
    
    // 视口左上角的坐标
    auto viewport_upper_left = camera_center - vec3(0, 0, focal_length) 
                             - viewport_u / 2 - viewport_v / 2;

    // 视口左上角像素的中心坐标
    auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

    std::cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; j++) {
        std::clog << "\rScanlines remainding: " << (image_height - j) << ' ' << std::flush;
        for (int i = 0; i < image_width; i++) {
            // 当前像素的中心坐标
            auto pixel_center = pixel00_loc + (i * pixel_delta_u) + (j * pixel_delta_v);
            // 当前像素的光线方向, 即光线追踪的那条光线
            auto ray_direction = pixel_center - camera_center;
            ray r(camera_center, ray_direction);

            color pixel_color = ray_color(r);
            write_color(std::cout, pixel_color);
        }
    }
    std::clog << "\rDone.                  \n";
}