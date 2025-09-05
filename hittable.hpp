#ifndef HITTABLE_H
#define HITTABLE_H

#include "ray.hpp"
#include "vec3.hpp"
#include "interval.hpp"

class material;

class hitRecord 
{
    public:
        point3 p;
        vec3 normal;
        std::shared_ptr<material> mat;
        double t;
        bool frontFace;

        void setFaceNormal(const ray& r, const vec3& outwardNormal)
        {
            frontFace = dot(outwardNormal, r.direction()) < 0;
            normal = frontFace ? outwardNormal : -outwardNormal;
        }
};

class hittable 
{
    public:
        virtual ~hittable() = default;
        virtual bool hit(const ray& r, interval rayT, hitRecord& rec) const = 0;
};

#endif