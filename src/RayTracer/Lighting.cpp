/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Lighting implementation
*/

#include "../../include/RayTracer/Lighting.hpp"
#include <algorithm>
#include <cmath>

Math::Vector3D computeAmbient(const Math::Vector3D& baseColor, RayTracer::AmbientLight& ambient)
{
    return baseColor * ambient.getColor() * ambient.getIntensity();
}

Math::Vector3D computeDiffuse(const Math::Vector3D& baseColor, const Math::Vector3D& normal, RayTracer::DirectionalLight& dirLight)
{
    Math::Vector3D toLight = (dirLight.getDir() * -1.0).normalize();
    double diff = std::max(0.0, normal.dot(toLight));
    return baseColor * dirLight.getColor() * dirLight.getIntensity() * diff;
}

Math::Vector3D computeDirectionalLighting(const Math::Vector3D& baseColor, const Math::Vector3D& normal, const Math::Point3D& hitPoint, const Math::Point3D& cameraPos, RayTracer::DirectionalLight& dirLight, double shininess)
{
    (void)hitPoint;

    Math::Vector3D normalN = normal.normalize();
    Math::Vector3D toLight = (dirLight.getDir() * -1.0).normalize();
    Math::Vector3D toCamera = (cameraPos - hitPoint).normalize();

    double Ka = 0.08;
    double Kd = 0.75;
    double Ks = 0.35;

    Math::Vector3D ambientComponent = baseColor * dirLight.getColor() * Ka * dirLight.getIntensity();
    double diffDot = std::max(0.0, normalN.dot(toLight));
    Math::Vector3D diffuseComponent = baseColor * dirLight.getColor() * Kd * dirLight.getIntensity() * diffDot;
    Math::Vector3D reflection = normalN * (2.0 * normalN.dot(toLight)) - toLight;
    double specDot = std::max(0.0, reflection.normalize().dot(toCamera));
    double specular = std::pow(specDot, shininess);
    Math::Vector3D specularComponent = dirLight.getColor() * Ks * dirLight.getIntensity() * specular;

    Math::Vector3D result = ambientComponent + diffuseComponent + specularComponent;
    auto clamp = [](double v) { return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v); };
    return Math::Vector3D(clamp(result.x), clamp(result.y), clamp(result.z));
}

Math::Vector3D computePointDiffuse(const Math::Vector3D& baseColor, const Math::Vector3D& normal, const Math::Point3D& hitPoint, RayTracer::PointLight& pointLight)
{
    Math::Vector3D toLight = (pointLight.getPosition() - hitPoint).normalize();
    double diff = std::max(0.0, normal.normalize().dot(toLight));
    return baseColor * pointLight.getColor() * pointLight.getIntensity() * diff;
}

Math::Vector3D computePhongLighting(const Math::Vector3D& baseColor, const Math::Vector3D& normal, const Math::Point3D& hitPoint, const Math::Point3D& cameraPos, RayTracer::PointLight& pointLight, double shininess)
{
    Math::Vector3D normalN = normal.normalize();
    Math::Vector3D toLight = (pointLight.getPosition() - hitPoint).normalize();
    Math::Vector3D toCamera = (cameraPos - hitPoint).normalize();

    double Ka = 0.1;
    double Kd = 0.7;
    double Ks = 0.8;

    Math::Vector3D ambientComponent = baseColor * pointLight.getColor() * Ka * 0.3;
    double diffDot = std::max(0.0, normalN.dot(toLight));
    Math::Vector3D diffuseComponent = baseColor * pointLight.getColor() * Kd * pointLight.getIntensity() * diffDot;

    Math::Vector3D reflection = normalN * (2.0 * normalN.dot(toLight)) - toLight;
    double specDot = std::max(0.0, reflection.normalize().dot(toCamera));
    double specular = std::pow(specDot, shininess);
    Math::Vector3D specularComponent = pointLight.getColor() * Ks * pointLight.getIntensity() * specular;

    Math::Vector3D result = ambientComponent + diffuseComponent + specularComponent;

    auto clamp = [](double v) { return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v); };
    return Math::Vector3D(clamp(result.x), clamp(result.y), clamp(result.z));
}

Math::Vector3D computeAmbientWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, RayTracer::AmbientLight& ambient)
{
    if (!texture)
        return Math::Vector3D(0.0, 0.0, 0.0);
    Math::Vector3D texColor = texture->getColor(u, v, Math::Vector3D(point.x, point.y, point.z));
    return texColor * ambient.getColor() * ambient.getIntensity();
}

Math::Vector3D computeDiffuseWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, const Math::Vector3D& normal, RayTracer::DirectionalLight& dirLight)
{
    if (!texture)
        return Math::Vector3D(0.0, 0.0, 0.0);
    Math::Vector3D texColor = texture->getColor(u, v, Math::Vector3D(point.x, point.y, point.z));
    Math::Vector3D toLight = (dirLight.getDir() * -1.0).normalize();
    double diff = std::max(0.0, normal.dot(toLight));
    return texColor * dirLight.getColor() * dirLight.getIntensity() * diff;
}

Math::Vector3D computeDirectionalLightingWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, const Math::Vector3D& normal, const Math::Point3D& hitPoint, const Math::Point3D& cameraPos, RayTracer::DirectionalLight& dirLight, double shininess)
{
    if (!texture)
        return Math::Vector3D(0.0, 0.0, 0.0);

    Math::Vector3D texColor = texture->getColor(u, v, Math::Vector3D(point.x, point.y, point.z));
    Math::Vector3D normalN = normal.normalize();
    Math::Vector3D toLight = (dirLight.getDir() * -1.0).normalize();
    Math::Vector3D toCamera = (cameraPos - hitPoint).normalize();

    double Ka = 0.08;
    double Kd = 0.75;
    double Ks = 0.35;

    Math::Vector3D ambientComponent = texColor * dirLight.getColor() * Ka * dirLight.getIntensity();
    double diffDot = std::max(0.0, normalN.dot(toLight));
    Math::Vector3D diffuseComponent = texColor * dirLight.getColor() * Kd * dirLight.getIntensity() * diffDot;
    Math::Vector3D reflection = normalN * (2.0 * normalN.dot(toLight)) - toLight;
    double specDot = std::max(0.0, reflection.normalize().dot(toCamera));
    double specular = std::pow(specDot, shininess);
    Math::Vector3D specularComponent = dirLight.getColor() * Ks * dirLight.getIntensity() * specular;

    Math::Vector3D result = ambientComponent + diffuseComponent + specularComponent;
    auto clamp = [](double v) { return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v); };
    return Math::Vector3D(clamp(result.x), clamp(result.y), clamp(result.z));
}

Math::Vector3D computePointDiffuseWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, const Math::Vector3D& normal, const Math::Point3D& hitPoint, RayTracer::PointLight& pointLight)
{
    if (!texture)
        return Math::Vector3D(0.0, 0.0, 0.0);
    Math::Vector3D texColor = texture->getColor(u, v, Math::Vector3D(point.x, point.y, point.z));
    Math::Vector3D toLight = (pointLight.getPosition() - hitPoint).normalize();
    double diff = std::max(0.0, normal.normalize().dot(toLight));
    return texColor * pointLight.getColor() * pointLight.getIntensity() * diff;
}

Math::Vector3D computePhongLightingWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, const Math::Vector3D& normal, const Math::Point3D& hitPoint, const Math::Point3D& cameraPos, RayTracer::PointLight& pointLight, double shininess)
{
    if (!texture)
        return Math::Vector3D(0.0, 0.0, 0.0);

    Math::Vector3D texColor = texture->getColor(u, v, Math::Vector3D(point.x, point.y, point.z));
    Math::Vector3D normalN = normal.normalize();
    Math::Vector3D toLight = (pointLight.getPosition() - hitPoint).normalize();
    Math::Vector3D toCamera = (cameraPos - hitPoint).normalize();

    double Ka = 0.1;
    double Kd = 0.7;
    double Ks = 0.8;

    Math::Vector3D ambientComponent = texColor * pointLight.getColor() * Ka * 0.3;
    double diffDot = std::max(0.0, normalN.dot(toLight));
    Math::Vector3D diffuseComponent = texColor * pointLight.getColor() * Kd * pointLight.getIntensity() * diffDot;
    Math::Vector3D reflection = normalN * (2.0 * normalN.dot(toLight)) - toLight;
    double specDot = std::max(0.0, reflection.normalize().dot(toCamera));
    double specular = std::pow(specDot, shininess);
    Math::Vector3D specularComponent = pointLight.getColor() * Ks * pointLight.getIntensity() * specular;

    Math::Vector3D result = ambientComponent + diffuseComponent + specularComponent;

    auto clamp = [](double v) { return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v); };
    return Math::Vector3D(clamp(result.x), clamp(result.y), clamp(result.z));
}
