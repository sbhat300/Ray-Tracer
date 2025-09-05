#ifndef SPHERE_H
#define SPHERE_H

#include "hittable.hpp"
#include "vec3.hpp"
#include "ray.hpp"
#include "material.hpp"

class sphere : public hittable 
{
    public:
        sphere(const point3& center, double radius, shared_ptr<material> mat): center(center), radius(std::fmax(0, radius)), mat(mat) {}

        bool hit(const ray& r, interval rayT, hitRecord& rec) const override
        {
            point3 oc = center - r.origin(); // C - Q;
            double a = r.direction().lengthSquared();
            double h = dot(r.direction(), oc);
            double c = oc.lengthSquared() - radius * radius;
            double discriminant = h * h - a * c;
            if(discriminant < 0) return false;

            double sqrtd = std::sqrt(discriminant);
            double root = (h - sqrtd) / a;
            if(!rayT.surrounds(root))
            {
                root = (h + sqrtd) / a;
                if(!rayT.surrounds(root)) return false;
            }

            rec.t = root;
            rec.p = r.at(rec.t);
            vec3 outwardNormal = (rec.p - center) / radius;
            rec.setFaceNormal(r, outwardNormal);
            rec.mat = mat;

            return true;
        }
    private:
        point3 center;
        double radius;
        shared_ptr<material> mat;
};

#endif