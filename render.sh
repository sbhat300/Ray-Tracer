#!/bin/sh

echo "Running CMake..."
cd build
make

echo "Outputing to image file"
cd ..
build/RayTracer > image.ppm            