#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.h"
#include "interval.h"
#include "vec3.h"

class sphere : public hittable {
    private:
        point3 center;
        double radius;
        shared_ptr<material> mat;

    public:
        sphere(const point3& center, double radius, shared_ptr<material> mat)
         : center(center), radius(std::fmax(0, radius)), mat(mat) {}

        bool hit(const ray& r, interval ray_t, hit_record& rec) const override {
            vec3 oc = center - r.origin();
            auto a = r.direction().norm2();
            auto h = dot(r.direction(), oc);
            auto c = oc.norm2() - radius * radius;

            auto discriminant = h * h - a * c;
            if (discriminant < 0) return false;

            auto sqrtd = std::sqrt(discriminant);

            // 两次试根, 找范围内的根
            auto root = (h - sqrtd) / a;
            if (!ray_t.surrounds(root)) {
                root = (h + sqrtd) / a;
                if (!ray_t.surrounds(root))
                    return false;
            }
            
            // 更新击中点信息
            rec.t = root;
            rec.p = r.at(rec.t);
            vec3 outward_normal = (rec.p - center) / radius;
            rec.set_face_normal(r, outward_normal);
            rec.mat = mat; // 击中点的材质为击中物体的材质

            return true;  
        }
};

#endif