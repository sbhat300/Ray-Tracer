#ifndef RTWEEKEND_H
#define RTWEEKEND_H

#include <memory>
#include <cmath>
#include <iostream>
#include <limits>
#include <cstdlib>

using std::make_shared;
using std::shared_ptr;

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

double degreesToRadians(double degrees) { return degrees * pi / 180.0; }
double randomDouble() { return std::rand() / (RAND_MAX + 1.0); } //Returns a double in the range [0, 1)
double randomDouble(double min, double max) { return min + (max - min) * randomDouble(); }

#include "color.hpp"
#include "interval.hpp"
#include "ray.hpp"
#include "vec3.hpp"

#endif