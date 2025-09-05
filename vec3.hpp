#ifndef VEC3_H
#define VEC3_H

#include <cmath>
#include <iostream>
#include <random>

class vec3
{
    public:
        double e[3];
        vec3(): e{0, 0, 0} {}
        vec3(double e0, double e1, double e3): e{e0, e1, e3} {}
        double x() const { return e[0]; }
        double y() const { return e[1]; }
        double z() const { return e[2]; }

        vec3 operator-() const { return vec3(-e[0], -e[1], -e[2]); }
        double operator[](int i) { return e[i]; }

        vec3 operator+=(const vec3& v) 
        { 
            e[0] += v.e[0];
            e[1] += v.e[1];
            e[2] += v.e[2];
            return *this;
        }

        vec3 operator*=(double t)
        {
            e[0] *= t;
            e[1] *= t;
            e[2] *= t;
            return *this;
        }

        vec3 operator/=(double t) { return *this *= 1 / t; }

        double lengthSquared() const { return e[0] * e[0] + e[1] * e[1] + e[2] * e[2]; }
        double length() const { return std::sqrt(lengthSquared()); }
        static vec3 random() { return vec3(randomDouble(), randomDouble(), randomDouble()); }
        static vec3 random(double min, double max) { return vec3(randomDouble(min, max), randomDouble(min, max), randomDouble(min, max)); }

        bool nearZero() const 
        {
            // Return true if the vector is close to zero in all dimensions.
            auto s = 1e-8;
            return (std::fabs(e[0]) < s) && (std::fabs(e[1]) < s) && (std::fabs(e[2]) < s);
        }
};

using point3 = vec3;

std::ostream& operator<<(std::ostream& out, const vec3& v) { return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2]; }
vec3 operator+(const vec3& u, const vec3& v) { return vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]); }
vec3 operator-(const vec3& u, const vec3& v) { return vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]); }
vec3 operator*(const vec3& u, const vec3& v) { return vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]); }
vec3 operator*(double t, const vec3& v) { return vec3(t * v.e[0], t * v.e[1], t * v.e[2]); }
vec3 operator*(const vec3& v, double t) { return vec3(t * v.e[0], t * v.e[1], t * v.e[2]); }
vec3 operator/(const vec3& v,  double t) { return 1 / t * v; }

vec3 unitVector(const vec3& v) { return v / v.length(); }
double dot(const vec3& u, const vec3& v) { return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2]; }
vec3 cross(const vec3& u, const vec3& v) 
{ 
    return vec3(u.e[1] * v.e[2] - u.e[2] * v.e[1],
                u.e[2] * v.e[0] - u.e[0] * v.e[2],
                u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}
vec3 randomUnitVector()
{
    while(true)
    {
        static std::random_device rd;
        static std::mt19937_64 gen(rd());
        static std::normal_distribution<> d;
        vec3 output = vec3(d(gen), d(gen), d(gen));
        if(1e-160 < output.lengthSquared()) return output / output.length();
    }
}
vec3 randomInUnitDisk()
{
    double theta = randomDouble(0, 2 * pi);
    vec3 output = vec3(std::cos(theta), std::sin(theta), 0);
    return output;
}
vec3 randomOnHemisphere(const vec3& normal)
{
    vec3 onUnitSphere = randomUnitVector();
    if(dot(onUnitSphere, normal) > 0) return onUnitSphere;
    else return -onUnitSphere;
}

vec3 reflect(const vec3& v, const vec3& n)
{
    return v - dot(v, n) * 2 * n;
}

vec3 refract(const vec3& uv, const vec3& n, double etaiOverEtat)
{
    double cosTheta = std::fmin(dot(-uv, n), 1.0);
    vec3 rOutPerp = etaiOverEtat * (uv + cosTheta * n);
    vec3 rOutParallel = -std::sqrt(std::fabs(1.0 - rOutPerp.lengthSquared())) * n;
    return rOutPerp + rOutParallel;
}

#endif