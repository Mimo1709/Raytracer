/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** SceneParser
*/
#ifndef SCENEPARSER_HPP_
#define SCENEPARSER_HPP_

#include <string>
#include <vector>
#include "../../include/Math/Vector3D.hpp"
#include "../../include/Math/Point3D.hpp"
#include "../../include/RayTracer/IPrimitive.hpp"

struct Color {
    int r, g, b;
};

struct Camera {
    int width, height;
    float x, y, z;
    float rx, ry, rz;
    float fov;
    int antialiasing = 1;
    bool adaptive = false;
    bool hasTarget = false;
    double tx = 0.0, ty = 0.0, tz = 0.0;
};

struct sphere {
    float x, y, z, radius;
    Color color;
    std::string texture = "";
};

struct Plane {
    char axis;
    float position;
    Color color;
    std::string texture = "";
};

struct Cone {
    char axis = 'Z';
    int direction = 1;
    float x, y, z, angle, height;
    float rx = 0, ry = 0, rz = 0;
    Color color;
    std::string texture = "";
};

struct Cylinder {
    float x, y, z, radius, height;
    float rx = 0, ry = 0, rz = 0;
    Color color;
    std::string texture = "";
};

struct Torus {
    float x, y, z;
    float majorRadius, minorRadius;
    Color color;
    std::string texture = "";
};

struct Triangle {
    float ax, ay, az;
    float bx, by, bz;
    float cx, cy, cz;
    Color color;
    std::string texture = "";
};

struct Mandelbulb {
    float x, y, z, scale;
    int power;
    int maxIter;
    Color color;
    std::string texture = "";
};

struct PointLight {
    float x, y, z;
    float intensity = 1.0f;
    Color color;
};

struct DirectionalLight {
    float x, y, z;
    float intensity = 1.0f;
    Color color;
};

struct AmbientLight {
    float intensity;
    Color color;
};

struct SceneModel {
    std::string filepath;
    double x = 0, y = 0, z = 0;
    double scale = 1.0;
    double rx = 0.0, ry = 0.0, rz = 0.0;
    Color color = {255, 255, 255};
    std::string texture = "";
    bool   ambientOcclusion = false;
    int    aoSamples = 32;
    double aoMaxDist = 5.0;
};

struct SceneData {
    Camera camera;
    std::string skyboxPath;
    std::string skyboxTexture;
    std::vector<sphere> spheres;
    std::vector<Plane> planes;
    std::vector<Cone> cones;
    std::vector<Cylinder> cylinders;
    std::vector<Torus> tori;
    std::vector<Triangle> triangles;
    std::vector<Mandelbulb> mandelbulbs;
    std::vector<PointLight> pointLights;
    std::vector<DirectionalLight> directionalLights;
    std::vector<AmbientLight> ambientLights;
    std::vector<SceneModel> models;
    bool ambientOcclusion = false;
    int aoSamples = 32;
    double aoMaxDist = 5.0;
    float ambientMultiplier = 0.2f;
    float diffuseMultiplier = 0.6f;
};

class SceneParser {
    public:
        SceneParser();
        ~SceneParser();
        SceneData parse(const std::string& sceneData);
        void display(const SceneData& sceneData);
    protected:
    private:
};

#endif /* !SCENEPARSER_HPP_ */