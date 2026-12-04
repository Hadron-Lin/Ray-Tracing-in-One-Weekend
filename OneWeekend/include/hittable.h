#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.h"
#include "interval.h"

class material;

// 击中点信息
class hit_record {
    public:
        point3 p; // 击中点
        vec3 normal; // 表面法线, 被设置为逆光线
        shared_ptr<material> mat;
        double t; // 击中时间
        bool front_face; // 外法线是否和光线同向

        // 法线与光线相逆
        void set_face_normal(const ray& r, const vec3& outward_normal) {
            front_face = dot(r.direction() , outward_normal) < 0;
            normal = front_face ? outward_normal : -outward_normal;
        }
};

// 可被击中的物体, 抽象基类, 无法实例化
class hittable {
    public:
        virtual ~hittable() = default;

        // 纯虚函数
        virtual bool hit(const ray& r, interval ray_t, hit_record& rec) const = 0;
};


#endif // HITTABLE_H