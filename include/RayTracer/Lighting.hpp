/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Lighting
*/

#ifndef LIGHTING_HPP_
#define LIGHTING_HPP_

#include "../../include/Math/Vector3D.hpp"
#include "../../include/Math/Point3D.hpp"
#include "../../lights/AmbientLight/AmbientLight.hpp"
#include "../../lights/DirectionalLight/DirectionalLight.hpp"
#include "../../lights/PointLight/PointLight.hpp"
#include "ITexture.hpp"

Math::Vector3D computeAmbient(const Math::Vector3D& baseColor, RayTracer::AmbientLight& ambient);
Math::Vector3D computeDiffuse(const Math::Vector3D& baseColor, const Math::Vector3D& normal, RayTracer::DirectionalLight& dirLight);
Math::Vector3D computeDirectionalLighting(const Math::Vector3D& baseColor, const Math::Vector3D& normal, const Math::Point3D& hitPoint, const Math::Point3D& cameraPos, RayTracer::DirectionalLight& dirLight, double shininess = 32.0);
Math::Vector3D computePointDiffuse(const Math::Vector3D& baseColor, const Math::Vector3D& normal, const Math::Point3D& hitPoint, RayTracer::PointLight& pointLight);
Math::Vector3D computePhongLighting(const Math::Vector3D& baseColor, const Math::Vector3D& normal, const Math::Point3D& hitPoint, const Math::Point3D& cameraPos, RayTracer::PointLight& pointLight, double shininess = 32.0);
Math::Vector3D computeAmbientWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, RayTracer::AmbientLight& ambient);
Math::Vector3D computeDiffuseWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, const Math::Vector3D& normal, RayTracer::DirectionalLight& dirLight);
Math::Vector3D computeDirectionalLightingWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, const Math::Vector3D& normal, const Math::Point3D& hitPoint, const Math::Point3D& cameraPos, RayTracer::DirectionalLight& dirLight, double shininess = 32.0);
Math::Vector3D computePointDiffuseWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, const Math::Vector3D& normal, const Math::Point3D& hitPoint, RayTracer::PointLight& pointLight);
Math::Vector3D computePhongLightingWithTexture(RayTracer::ITexture* texture, const Math::Point3D& point, double u, double v, const Math::Vector3D& normal, const Math::Point3D& hitPoint, const Math::Point3D& cameraPos, RayTracer::PointLight& pointLight, double shininess = 32.0 );

#endif /* !LIGHTING_HPP_ */
