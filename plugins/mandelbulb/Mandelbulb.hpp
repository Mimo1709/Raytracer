/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Mandelbulb
*/

#pragma once
#include "../../include/RayTracer/APrimitive.hpp"
#include "../../include/RayTracer/AABB.hpp"
#include "../../include/Math/Point3D.hpp"
#include "../../include/Math/Vector3D.hpp"

namespace RayTracer {

    class Mandelbulb : public APrimitive {
    public:
        // center  : position dans la scène
        // scale   : taille en unités monde (ex: 60)
        // power   : puissance du bulb (8 = classique, 4 = plus doux)
        // maxIter : précision (64 = bon équilibre vitesse/qualité)
        Mandelbulb(Math::Point3D center, double scale, Math::Vector3D color, int power = 8, int maxIter = 64);

        ~Mandelbulb() override = default;

        bool hits(Ray& r) override;
        Math::Vector3D getNormal(Math::Point3D pt) override;
        std::pair<double, double> getUV(Math::Point3D point) const override;
        AABB getBounds() const override;

    private:
        Math::Point3D _center;
        double _scale;
        int _power;
        int _maxIter;

        // Estimateur de distance — cœur du Mandelbulb
        double _DE(const Math::Vector3D& pos) const;

        // Gradient par différences finies → normale
        Math::Vector3D _gradient(const Math::Vector3D& pos) const;
    };

} // namespace RayTracer