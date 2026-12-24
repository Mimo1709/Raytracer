/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** OBJLoader
*/

#include "../../include/RayTracer/OBJLoader.hpp"
#include "../../include/RayTracer/PrimitiveFactory.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cmath>

using namespace RayTracer;

OBJModel OBJLoader::loadOBJ(const std::string& filepath, const Math::Vector3D& color)
{
    OBJModel model;
    model.color = color;

    std::ifstream file(filepath);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open OBJ file: " << filepath << std::endl;
        throw std::runtime_error("Failed to open OBJ file: " + filepath);
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;

        if (line.substr(0, 2) == "v ") {
            parseVertex(line, model.vertices);
        } else if (line.substr(0, 3) == "vn ") {
            parseNormal(line, model.normals);
        } else if (line.substr(0, 2) == "f ") {
            parseFace(line, model.faces);
        }
    }

    file.close();
    std::cout << "Loaded OBJ: " << filepath << " (" << model.vertices.size() << " vertices, " << model.faces.size() << " faces)" << std::endl;
    return model;
}

void OBJLoader::parseVertex(const std::string& line, std::vector<Math::Point3D>& vertices)
{
    std::istringstream iss(line);
    std::string v;
    double x, y, z;

    iss >> v >> x >> y >> z;
    vertices.push_back(Math::Point3D(x, y, z));
}

void OBJLoader::parseNormal(const std::string& line, std::vector<Math::Vector3D>& normals)
{
    std::istringstream iss(line);
    std::string vn;
    double x, y, z;

    iss >> vn >> x >> y >> z;
    normals.push_back(Math::Vector3D(x, y, z).normalize());
}

void OBJLoader::parseFace(const std::string& line, std::vector<std::array<unsigned int, 3>>& faces)
{
    std::istringstream iss(line);
    std::string f;
    iss >> f;

    unsigned int indices[3];
    for (int i = 0; i < 3; ++i) {
        std::string vertexStr;
        iss >> vertexStr;

        size_t slashPos = vertexStr.find('/');
        int vertexIdx = std::stoi(vertexStr.substr(0, slashPos)) - 1;
        indices[i] = static_cast<unsigned int>(vertexIdx);
    }

    faces.push_back({indices[0], indices[1], indices[2]});
}

std::vector<IPrimitive*> OBJLoader::createTriangles(const OBJModel& model, PrimitiveFactory* factory, double offsetX, double offsetY, double offsetZ, double scale, double rotX, double rotY, double rotZ)
{
    std::vector<IPrimitive*> triangles;

    std::cout << "[DEBUG] createTriangles: offset=(" << offsetX << ", " << offsetY << ", " << offsetZ << ") scale=" << scale << std::endl;
    std::cout << "[DEBUG] Model has " << model.vertices.size() << " vertices, " << model.faces.size() << " faces" << std::endl;

    for (const auto& face : model.faces) {
        if (face[0] < model.vertices.size() &&
            face[1] < model.vertices.size() &&
            face[2] < model.vertices.size()) {

            // Apply scale
            double x0 = model.vertices[face[0]].x * scale;
            double y0 = model.vertices[face[0]].y * scale;
            double z0 = model.vertices[face[0]].z * scale;
            double x1 = model.vertices[face[1]].x * scale;
            double y1 = model.vertices[face[1]].y * scale;
            double z1 = model.vertices[face[1]].z * scale;
            double x2 = model.vertices[face[2]].x * scale;
            double y2 = model.vertices[face[2]].y * scale;
            double z2 = model.vertices[face[2]].z * scale;

            // Convert degrees to radians
            double rx = rotX * M_PI / 180.0;
            double ry = rotY * M_PI / 180.0;
            double rz = rotZ * M_PI / 180.0;

            auto rotate = [&](double& x, double& y, double& z) {
                // Rotate X
                double cy = std::cos(rx);
                double sy = std::sin(rx);
                double y1r = y * cy - z * sy;
                double z1r = y * sy + z * cy;
                double x1r = x;

                // Rotate Y
                double cy2 = std::cos(ry);
                double sy2 = std::sin(ry);
                double x2r = x1r * cy2 + z1r * sy2;
                double z2r = -x1r * sy2 + z1r * cy2;
                double y2r = y1r;

                // Rotate Z
                double cz = std::cos(rz);
                double sz = std::sin(rz);
                double x3r = x2r * cz - y2r * sz;
                double y3r = x2r * sz + y2r * cz;
                double z3r = z2r;

                x = x3r;
                y = y3r;
                z = z3r;
            };

            rotate(x0, y0, z0);
            rotate(x1, y1, z1);
            rotate(x2, y2, z2);

            Math::Point3D v0(x0 + offsetX, y0 + offsetY, z0 + offsetZ);
            Math::Point3D v1(x1 + offsetX, y1 + offsetY, z1 + offsetZ);
            Math::Point3D v2(x2 + offsetX, y2 + offsetY, z2 + offsetZ);

            IPrimitive* tri = factory->CreateTriangle(v0, v1, v2, model.color);
            if (tri) {
                triangles.push_back(tri);
            }
        }
    }

    std::cout << "[DEBUG] Created " << triangles.size() << " triangles" << std::endl;

    return triangles;
}
