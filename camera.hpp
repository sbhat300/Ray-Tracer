#ifndef CAMERA_H
#define CAMERA_H

#include "hittable.hpp"
#include "rtweekend.hpp"
#include "material.hpp"

class camera 
{
    public:
        double aspectRatio = 16.0 / 9.0;
        int imageWidth = 400;
        int samplesPerPixel = 10;
        int maxDepth = 10;

        double vfov = 90;
        point3 lookFrom = point3(0, 0, 0);
        point3 lookAt = point3(0, 0, -1);
        vec3 vup = vec3(0, 1, 0);

        double defocusAngle = 0; 
        double focusDist = 10;

        void render(const hittable& world)
        {
            initialize();
            std::cout << "P3\n" << imageWidth << ' ' << imageHeight << "\n255\n";
            for (int j = 0; j < imageHeight; j++) 
            {
                std::clog << "\rScanlines Remaining: " << (imageHeight - j) << " " << std::flush;
                for (int i = 0; i < imageWidth; i++) 
                {
                    color pixelColor(0, 0, 0);
                    for(int sample = 0; sample < samplesPerPixel; sample++)
                    {
                        ray r = getRay(i, j);
                        pixelColor += rayColor(r, maxDepth, world);
                    }
                    writeColor(std::cout, pixelColor * pixelSamplesScale);
                }
            }
            std::clog << "\rDone.                              \n";
        }
    
    private:
        int imageHeight;
        point3 center;
        point3 pixel00Loc;
        vec3 pixelDeltaU;
        vec3 pixelDeltaV;
        double pixelSamplesScale;
        vec3 v, u, w;
        vec3 defocusDiskU;
        vec3 defocusDiskV;

        void initialize()
        {
            pixelSamplesScale = 1.0 / samplesPerPixel;
            
            center = lookFrom;

            //Setup image
            imageHeight = int(imageWidth / aspectRatio);
            imageHeight = (imageHeight < 1) ? 1 : imageHeight;

            //Setup camera with new image size parameters
            double theta = degreesToRadians(vfov);
            double h = std::tan(theta / 2);
            double viewportHeight = 2.0 * h * focusDist;
            double viewportWidth = viewportHeight * (double(imageWidth) / imageHeight);

            w = unitVector(lookFrom - lookAt);
            u = unitVector(cross(vup, w));
            v = cross(w, u);

            //Viewport width and height vectors
            point3 viewportU = viewportWidth * u;
            point3 viewportV = viewportHeight * -v;

            //Pixel step vectors
            pixelDeltaU = viewportU / imageWidth;
            pixelDeltaV = viewportV / imageHeight;

            //Top left of viewport and pixel locations
            point3 viewportUpperLeft = center - focusDist * w - viewportU / 2 - viewportV / 2;
            pixel00Loc = viewportUpperLeft + 0.5 * (pixelDeltaU + pixelDeltaV);

            double defocusRadius = focusDist * std::tan(degreesToRadians(defocusAngle / 2));
            defocusDiskU = u * defocusRadius;
            defocusDiskV = v * defocusRadius;
        }

        ray getRay(int i, int j) 
        {
            vec3 offset = sampleSquare();
            point3 pixelSample = pixel00Loc + pixelDeltaU * (i + offset.x()) + pixelDeltaV * (j + offset.y());
            point3 rayOrigin = defocusAngle <= 0 ? center : defocusDiskSample();
            point3 rayDirection = pixelSample - rayOrigin;
            return ray(rayOrigin, rayDirection);
        }

        vec3 sampleSquare() const
        {
            return vec3(randomDouble() - 0.5, randomDouble() - 0.5, 0);
        }

        point3 defocusDiskSample()
        {
            vec3 p = randomInUnitDisk();
            return center + p[0] * defocusDiskU + p[1] * defocusDiskV;
        }

        color rayColor(const ray& r, int depth, const hittable& world) const 
        {
            if(depth <= 0) return color(0, 0, 0);

            hitRecord rec;
            if(world.hit(r, interval(0.001, infinity), rec)) 
            {
                ray scattered;
                color attenuation;
                if(rec.mat->scatter(r, rec, attenuation, scattered))
                    return attenuation * rayColor(scattered, depth - 1, world);
                return color(0, 0, 0);
            }

            point3 unitDirection = unitVector(r.direction());
            double a = 0.5 * (unitDirection.y() + 1.0); //blending value
            return (1 - a) * color(1, 1, 1) + a * color(0.5, 0.7, 1.0);
        } 
};

#endif