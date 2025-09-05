#ifndef COLOR_H
#define COLOR_H

#include <iostream>
#include <cmath>
#include "interval.hpp"
#include "vec3.hpp"

using color = vec3;

const double gammaCorrectFactor = (double)1 / 2.2;

double linearToGamma(double linearComponent)
{
    if(linearComponent > 0) return std::pow(linearComponent, gammaCorrectFactor);
    return 0;
}

void writeColor(std::ostream& out, const color& pixelColor)
{
    static const interval intensity(0.000, 0.999);
    int r = int(intensity.clamp(linearToGamma(pixelColor.x())) * 256);
    int g = int(intensity.clamp(linearToGamma(pixelColor.y())) * 256);
    int b = int(intensity.clamp(linearToGamma(pixelColor.z())) * 256);
    
    out << r << ' ' << g << ' ' << b << '\n';
}

#endif