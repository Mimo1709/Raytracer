#ifndef OBJLOADER_HPP_
#define OBJLOADER_HPP_

#include <string>
#include <vector>
#include <array>
#include "IPrimitive.hpp"
#include "Math/Point3D.hpp"
#include "Math/Vector3D.hpp"
#include "PrimitiveFactory.hpp"

namespace RayTracer {

    struct OBJModel {
        std::vector<Math::Point3D> vertices;
        std::vector<Math::Vector3D> normals;
        std::vector<std::array<unsigned int, 3>> faces;
        Math::Vector3D color;
    };

    class OBJLoader {
    public:
        static OBJModel loadOBJ(const std::string& filepath, const Math::Vector3D& color = Math::Vector3D(1.0, 1.0, 1.0));
        static std::vector<IPrimitive*> createTriangles(const OBJModel& model, PrimitiveFactory* factory, double offsetX = 0, double offsetY = 0, double offsetZ = 0, double scale = 1.0, double rotX = 0.0, double rotY = 0.0, double rotZ = 0.0);

    private:
        static void parseVertex(const std::string& line, std::vector<Math::Point3D>& vertices);
        static void parseNormal(const std::string& line, std::vector<Math::Vector3D>& normals);
        static void parseFace(const std::string& line, std::vector<std::array<unsigned int, 3>>& faces);
    };

}

#endif /* !OBJLOADER_HPP_ */
