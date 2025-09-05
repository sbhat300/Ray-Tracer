cmake_minimum_required(VERSION 3.5.0)
project(RayTracer VERSION 2.5.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)

add_executable(${PROJECT_NAME}  ${PROJECT_SOURCE_DIR}/main.cpp
                                ${PROJECT_SOURCE_DIR}/vec3.hpp
                                ${PROJECT_SOURCE_DIR}/color.hpp
                                ${PROJECT_SOURCE_DIR}/ray.hpp
                                ${PROJECT_SOURCE_DIR}/hittable.hpp
                                ${PROJECT_SOURCE_DIR}/sphere.hpp
                                ${PROJECT_SOURCE_DIR}/hittableList.hpp
                                ${PROJECT_SOURCE_DIR}/rtweekend.hpp
                                ${PROJECT_SOURCE_DIR}/interval.hpp
                                ${PROJECT_SOURCE_DIR}/material.hpp)