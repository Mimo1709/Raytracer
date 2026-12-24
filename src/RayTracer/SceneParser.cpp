/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** SceneParser
*/

#include "../../include/RayTracer/SceneParser.hpp"
#include <fstream>
#include <iostream>
#include <sstream>
#include <regex>
#include <stdexcept>


SceneParser::SceneParser()
{
}

SceneParser::~SceneParser()
{
}

static float getFloatValue(const std::string& json, const std::string& key)
{
    std::regex pattern(key + "\\s*:\\s*([-+]?[0-9]*\\.?[0-9]+(?:[eE][-+]?[0-9]+)?)");
    std::smatch match;
    if (std::regex_search(json, match, pattern))
        return std::stof(match[1]);
    throw std::runtime_error("Key not found: " + key);
}

static std::string getStringValue(const std::string& json, const std::string& key)
{
    std::regex pattern(key + "\\s*:\\s*\"([^\"]+)\"");
    std::smatch match;
    if (std::regex_search(json, match, pattern))
        return match[1];
    throw std::runtime_error("Key not found: " + key);
}

static std::string extractObject(const std::string& json, const std::string& key)
{
    size_t start = json.find(key);
    if (start == std::string::npos)
        throw std::runtime_error("Object not found: " + key);

    size_t colon = json.find(":", start);
    if (colon == std::string::npos)
        throw std::runtime_error("Invalid JSON format for: " + key);

    size_t firstChar = json.find_first_not_of(" \t\r\n", colon + 1);
    if (firstChar == std::string::npos || json[firstChar] != '{')
        throw std::runtime_error("Invalid JSON format for: " + key);

    start = firstChar;

    int braceCount = 0;
    size_t end = start;
    for (size_t i = start; i < json.length(); ++i) {
        if (json[i] == '{') braceCount++;
        else if (json[i] == '}') braceCount--;
        if (braceCount == 0) {
            end = i;
            break;
        }
    }
    return json.substr(start, end - start + 1);
}

static std::string extractArray(const std::string& json, const std::string& key)
{
    size_t start = json.find(key);
    if (start == std::string::npos)
        return "[]";

    size_t colon = json.find(":", start);
    if (colon == std::string::npos)
        return "[]";

    size_t firstChar = json.find_first_not_of(" \t\r\n", colon + 1);
    if (firstChar == std::string::npos || json[firstChar] != '[')
        return "[]";

    start = firstChar;

    int bracketCount = 0;
    size_t end = start;
    for (size_t i = start; i < json.length(); ++i) {
        if (json[i] == '[') bracketCount++;
        else if (json[i] == ']') bracketCount--;
        if (bracketCount == 0) {
            end = i;
            break;
        }
    }
    return json.substr(start, end - start + 1);
}

static std::vector<std::string> extractArrayElements(const std::string& arrayStr)
{
    std::vector<std::string> elements;
    int braceCount = 0;
    size_t start = 0;

    for (size_t i = 1; i < arrayStr.length() - 1; ++i) {
        if (arrayStr[i] == '{') {
            if (braceCount == 0)
                start = i;
            braceCount++;
        } else if (arrayStr[i] == '}') {
            braceCount--;
            if (braceCount == 0) {
                elements.push_back(arrayStr.substr(start, i - start + 1));
            }
        }
    }
    return elements;
}

SceneData SceneParser::parse(const std::string& sceneData)
{
    std::ifstream file(sceneData);
    if (!file.is_open())
        throw std::runtime_error("Failed to open scene file: " + sceneData);

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string json = buffer.str();
    SceneData scene;

    try {
        std::string cameraObj = extractObject(json, "\"camera\"");

        std::string resObj = extractObject(cameraObj, "\"resolution\"");
        scene.camera.width  = static_cast<int>(getFloatValue(resObj, "\"width\""));
        scene.camera.height = static_cast<int>(getFloatValue(resObj, "\"height\""));

        std::string posObj = extractObject(cameraObj, "\"position\"");
        scene.camera.x = getFloatValue(posObj, "\"x\"");
        scene.camera.y = getFloatValue(posObj, "\"y\"");
        scene.camera.z = getFloatValue(posObj, "\"z\"");

        std::string rotObj = extractObject(cameraObj, "\"rotation\"");
        scene.camera.rx = getFloatValue(rotObj, "\"x\"");
        scene.camera.ry = getFloatValue(rotObj, "\"y\"");
        scene.camera.rz = getFloatValue(rotObj, "\"z\"");

        scene.camera.fov = getFloatValue(cameraObj, "\"fieldOfView\"");
        try {
            scene.camera.antialiasing = static_cast<int>(getFloatValue(cameraObj, "\"antialiasing\""));
        } catch (...) {
            scene.camera.antialiasing = 1;
        }
        try {
            std::regex adaptivePattern("\"adaptive\"\\s*:\\s*(true|false)");
            std::smatch match;
            if (std::regex_search(cameraObj, match, adaptivePattern)) {
                scene.camera.adaptive = (match[1] == "true");
            }
        } catch (...) {
            scene.camera.adaptive = false;
        }

        try {
            std::string targetObj = extractObject(cameraObj, "\"target\"");
            scene.camera.tx = getFloatValue(targetObj, "\"x\"");
            scene.camera.ty = getFloatValue(targetObj, "\"y\"");
            scene.camera.tz = getFloatValue(targetObj, "\"z\"");
            scene.camera.hasTarget = true;
        } catch (...) {
            scene.camera.hasTarget = false;
        }

        try {
            std::regex aoPattern("\"ambientOcclusion\"\\s*:\\s*(true|false)");
            std::smatch match;
            if (std::regex_search(cameraObj, match, aoPattern)) {
                scene.ambientOcclusion = (match[1] == "true");
            }
        } catch (...) {
            scene.ambientOcclusion = false;
        }

        try {
            scene.aoSamples = static_cast<int>(getFloatValue(cameraObj, "\"aoSamples\""));
        } catch (...) {
            scene.aoSamples = 32;
        }

        try {
            scene.aoMaxDist = getFloatValue(cameraObj, "\"aoMaxDist\"");
        } catch (...) {
            scene.aoMaxDist = 5.0;
        }

        try {
            std::string skyboxObj = extractObject(json, "\"skybox\"");
            try {
                scene.skyboxPath = getStringValue(skyboxObj, "\"filepath\"");
            } catch (...) {
                scene.skyboxPath = "";
            }
            try {
                scene.skyboxTexture = getStringValue(skyboxObj, "\"texture\"");
            } catch (...) {
                scene.skyboxTexture = "";
            }
        } catch (...) {
            scene.skyboxPath = "";
            scene.skyboxTexture = "";
        }

        std::string primObj = extractObject(json, "\"primitives\"");

        std::string spheresArray = extractArray(primObj, "\"spheres\"");
        for (const auto& elem : extractArrayElements(spheresArray)) {
            sphere s;
            s.x = getFloatValue(elem, "\"x\"");
            s.y = getFloatValue(elem, "\"y\"");
            s.z = getFloatValue(elem, "\"z\"");
            s.radius = getFloatValue(elem, "\"r\"");
            std::string colorObj = extractObject(elem, "\"color\"");
            s.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
            s.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
            s.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
            try {
                s.texture = getStringValue(elem, "\"texture\"");
            } catch (...) {
                s.texture = "";
            }
            scene.spheres.push_back(s);
        }

        std::string planesArray = extractArray(primObj, "\"planes\"");
        for (const auto& elem : extractArrayElements(planesArray)) {
            Plane p;
            p.axis = getStringValue(elem, "\"axis\"")[0];
            p.position = getFloatValue(elem, "\"position\"");
            std::string colorObj = extractObject(elem, "\"color\"");
            p.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
            p.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
            p.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
            try {
                p.texture = getStringValue(elem, "\"texture\"");
            } catch (...) {
                p.texture = "";
            }
            scene.planes.push_back(p);
        }

        std::string conesArray = extractArray(primObj, "\"cones\"");
        for (const auto& elem : extractArrayElements(conesArray)) {
            Cone c;

            try {
                c.axis = getStringValue(elem, "\"axis\"")[0];
            } catch (...) {
                c.axis = 'Z';
            }

            try {
                c.direction = static_cast<int>(getFloatValue(elem, "\"direction\""));
            } catch (...) {
                c.direction = 1;
            }

            c.x = getFloatValue(elem, "\"x\"");
            c.y = getFloatValue(elem, "\"y\"");
            c.z = getFloatValue(elem, "\"z\"");
            c.angle = getFloatValue(elem, "\"angle\"");
            c.height = getFloatValue(elem, "\"height\"");

            try {
                std::string rotObj = extractObject(elem, "\"rotation\"");
                c.rx = getFloatValue(rotObj, "\"x\"");
                c.ry = getFloatValue(rotObj, "\"y\"");
                c.rz = getFloatValue(rotObj, "\"z\"");
            } catch (...) {
                c.rx = c.ry = c.rz = 0;
            }

            std::string colorObj = extractObject(elem, "\"color\"");
            c.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
            c.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
            c.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
            try {
                c.texture = getStringValue(elem, "\"texture\"");
            } catch (...) {
                c.texture = "";
            }
            scene.cones.push_back(c);
        }

        std::string cylindersArray = extractArray(primObj, "\"cylinders\"");
        for (const auto& elem : extractArrayElements(cylindersArray)) {
            Cylinder c;
            c.x = getFloatValue(elem, "\"x\"");
            c.y = getFloatValue(elem, "\"y\"");
            c.z = getFloatValue(elem, "\"z\"");
            c.height = getFloatValue(elem, "\"height\"");

            try {
                c.radius = getFloatValue(elem, "\"radius\"");
            } catch (...) {
                c.radius = getFloatValue(elem, "\"r\"");
            }

            try {
                std::string rotObj = extractObject(elem, "\"rotation\"");
                c.rx = getFloatValue(rotObj, "\"x\"");
                c.ry = getFloatValue(rotObj, "\"y\"");
                c.rz = getFloatValue(rotObj, "\"z\"");
            } catch (...) {
                c.rx = c.ry = c.rz = 0;
            }

            std::string colorObj = extractObject(elem, "\"color\"");
            c.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
            c.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
            c.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
            try {
                c.texture = getStringValue(elem, "\"texture\"");
            } catch (...) {
                c.texture = "";
            }
            scene.cylinders.push_back(c);
        }

        std::string toriArray = extractArray(primObj, "\"tori\"");
        for (const auto& elem : extractArrayElements(toriArray)) {
            Torus t;
            t.x = getFloatValue(elem, "\"x\"");
            t.y = getFloatValue(elem, "\"y\"");
            t.z = getFloatValue(elem, "\"z\"");
            t.majorRadius = getFloatValue(elem, "\"majorRadius\"");
            t.minorRadius = getFloatValue(elem, "\"minorRadius\"");

            std::string colorObj = extractObject(elem, "\"color\"");
            t.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
            t.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
            t.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
            try {
                t.texture = getStringValue(elem, "\"texture\"");
            } catch (...) {
                t.texture = "";
            }
            scene.tori.push_back(t);
        }

        std::string trianglesArray = extractArray(primObj, "\"triangles\"");
        for (const auto& elem : extractArrayElements(trianglesArray)) {
            Triangle t;
            t.ax = getFloatValue(elem, "\"ax\"");
            t.ay = getFloatValue(elem, "\"ay\"");
            t.az = getFloatValue(elem, "\"az\"");
            t.bx = getFloatValue(elem, "\"bx\"");
            t.by = getFloatValue(elem, "\"by\"");
            t.bz = getFloatValue(elem, "\"bz\"");
            t.cx = getFloatValue(elem, "\"cx\"");
            t.cy = getFloatValue(elem, "\"cy\"");
            t.cz = getFloatValue(elem, "\"cz\"");

            std::string colorObj = extractObject(elem, "\"color\"");
            t.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
            t.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
            t.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
            try {
                t.texture = getStringValue(elem, "\"texture\"");
            } catch (...) {
                t.texture = "";
            }
            scene.triangles.push_back(t);
        }

        std::string mandelbulbsArray = extractArray(primObj, "\"fractals\"");
        for (const auto& elem : extractArrayElements(mandelbulbsArray)) {
            Mandelbulb f;
            f.x = getFloatValue(elem, "\"x\"");
            f.y = getFloatValue(elem, "\"y\"");
            f.z = getFloatValue(elem, "\"z\"");
            f.scale = getFloatValue(elem, "\"scale\"");
            f.power = getFloatValue(elem, "\"power\"");
            f.maxIter = getFloatValue(elem, "\"iterations\"");

            std::string colorObj = extractObject(elem, "\"color\"");
            f.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
            f.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
            f.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));

            try {
                f.texture = getStringValue(elem, "\"texture\"");
            } catch (...) {
                f.texture = "";
            }
            scene.mandelbulbs.push_back(f);
        }

        std::string modelsArray = extractArray(primObj, "\"models\"");
        for (const auto& elem : extractArrayElements(modelsArray)) {
            SceneModel m;
            m.filepath = getStringValue(elem, "\"filepath\"");
            try {
                m.x = getFloatValue(elem, "\"x\"");
            } catch (...) {
                m.x = 0;
            }
            try {
                m.y = getFloatValue(elem, "\"y\"");
            } catch (...) {
                m.y = 0;
            }
            try {
                m.z = getFloatValue(elem, "\"z\"");
            } catch (...) {
                m.z = 0;
            }

            try {
                m.scale = getFloatValue(elem, "\"scale\"");
            } catch (...) {
                m.scale = 1.0;
            }
            try {
                m.rx = getFloatValue(elem, "\"rx\"");
            } catch (...) {
                m.rx = 0.0;
            }
            try {
                m.ry = getFloatValue(elem, "\"ry\"");
            } catch (...) {
                m.ry = 0.0;
            }
            try {
                m.rz = getFloatValue(elem, "\"rz\"");
            } catch (...) {
                m.rz = 0.0;
            }

            std::string colorObj = extractObject(elem, "\"color\"");
            m.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
            m.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
            m.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));

            try {
                m.texture = getStringValue(elem, "\"texture\"");
            } catch (...) {
                m.texture = "";
            }
            scene.models.push_back(m);
        }

        try {
            std::string includeStr = getStringValue(json, "\"include\"");
            std::cerr << "[SceneParser] Inclusion de scène: " << includeStr << std::endl;
            
            SceneData includedScene = parse(includeStr);
            
            scene.spheres.insert(scene.spheres.end(), 
                                includedScene.spheres.begin(), 
                                includedScene.spheres.end());
            scene.planes.insert(scene.planes.end(), 
                               includedScene.planes.begin(), 
                               includedScene.planes.end());
            scene.cones.insert(scene.cones.end(), 
                              includedScene.cones.begin(), 
                              includedScene.cones.end());
            scene.cylinders.insert(scene.cylinders.end(), 
                                  includedScene.cylinders.begin(), 
                                  includedScene.cylinders.end());
            scene.tori.insert(scene.tori.end(), 
                             includedScene.tori.begin(), 
                             includedScene.tori.end());
            scene.triangles.insert(scene.triangles.end(), 
                                  includedScene.triangles.begin(), 
                                  includedScene.triangles.end());
            scene.mandelbulbs.insert(scene.mandelbulbs.end(), 
                                      includedScene.mandelbulbs.begin(), 
                                      includedScene.mandelbulbs.end());
            scene.models.insert(scene.models.end(), 
                               includedScene.models.begin(), 
                               includedScene.models.end());

            scene.pointLights.insert(scene.pointLights.end(), 
                                    includedScene.pointLights.begin(), 
                                    includedScene.pointLights.end());
            scene.directionalLights.insert(scene.directionalLights.end(), 
                                          includedScene.directionalLights.begin(), 
                                          includedScene.directionalLights.end());
            scene.ambientLights.insert(scene.ambientLights.end(), 
                                      includedScene.ambientLights.begin(), 
                                      includedScene.ambientLights.end());

            if (scene.skyboxPath.empty())
                scene.skyboxPath = includedScene.skyboxPath;
            if (scene.skyboxTexture.empty())
                scene.skyboxTexture = includedScene.skyboxTexture;
        } catch (...) {
        }

        std::string lightsObj = extractObject(json, "\"lights\"");

        try {
            scene.ambientMultiplier = getFloatValue(lightsObj, "\"ambient\"");
        } catch (...) {
            scene.ambientMultiplier = 0.2f;
        }

        try {
            scene.diffuseMultiplier = getFloatValue(lightsObj, "\"diffuse\"");
        } catch (...) {
            scene.diffuseMultiplier = 0.6f;
        }

        std::string pointArray = extractArray(lightsObj, "\"point\"");
        for (const auto& elem : extractArrayElements(pointArray)) {
            PointLight l;
            l.x = getFloatValue(elem, "\"x\"");
            l.y = getFloatValue(elem, "\"y\"");
            l.z = getFloatValue(elem, "\"z\"");

            try {
                l.intensity = getFloatValue(elem, "\"intensity\"");
            } catch (...) {
                l.intensity = 1.0f;
            }

            try {
                std::string colorObj = extractObject(elem, "\"color\"");
                l.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
                l.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
                l.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
            } catch (...) {
                l.color.r = 255;
                l.color.g = 255;
                l.color.b = 255;
            }

            scene.pointLights.push_back(l);
        }

        std::string dirArray = extractArray(lightsObj, "\"directional\"");
        for (const auto& elem : extractArrayElements(dirArray)) {
            DirectionalLight l;
            l.x = getFloatValue(elem, "\"x\"");
            l.y = getFloatValue(elem, "\"y\"");
            l.z = getFloatValue(elem, "\"z\"");

            try {
                l.intensity = getFloatValue(elem, "\"intensity\"");
            } catch (...) {
                l.intensity = 1.0f;
            }

            try {
                std::string colorObj = extractObject(elem, "\"color\"");
                l.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
                l.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
                l.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
            } catch (...) {
                l.color.r = 255;
                l.color.g = 255;
                l.color.b = 255;
            }

            scene.directionalLights.push_back(l);
        }

        std::string ambientArray = extractArray(lightsObj, "\"ambient\"");
        if (ambientArray != "[]") {
            for (const auto& elem : extractArrayElements(ambientArray)) {
                AmbientLight l;
                try {
                    l.intensity = getFloatValue(elem, "\"intensity\"");
                } catch (...) {
                    l.intensity = 1.0f;
                }

                try {
                    std::string colorObj = extractObject(elem, "\"color\"");
                    l.color.r = static_cast<int>(getFloatValue(colorObj, "\"r\""));
                    l.color.g = static_cast<int>(getFloatValue(colorObj, "\"g\""));
                    l.color.b = static_cast<int>(getFloatValue(colorObj, "\"b\""));
                } catch (...) {
                    l.color.r = 255;
                    l.color.g = 255;
                    l.color.b = 255;
                }

                scene.ambientLights.push_back(l);
            }
        }

        // ── Scene Inclusion ──────────────────────────────────────────────────
        // Charger les scènes incluses et fusionner leurs primitives/lumières
        try {
            std::string includeStr = getStringValue(json, "\"include\"");
            std::cerr << "[SceneParser] Inclusion de scène: " << includeStr << std::endl;
            
            SceneData includedScene = parse(includeStr);
            
            // Fusionner les primitives
            scene.spheres.insert(scene.spheres.end(), 
                                includedScene.spheres.begin(), 
                                includedScene.spheres.end());
            scene.planes.insert(scene.planes.end(), 
                               includedScene.planes.begin(), 
                               includedScene.planes.end());
            scene.cones.insert(scene.cones.end(), 
                              includedScene.cones.begin(), 
                              includedScene.cones.end());
            scene.cylinders.insert(scene.cylinders.end(), 
                                  includedScene.cylinders.begin(), 
                                  includedScene.cylinders.end());
            scene.triangles.insert(scene.triangles.end(), 
                                  includedScene.triangles.begin(), 
                                  includedScene.triangles.end());
            scene.mandelbulbs.insert(scene.mandelbulbs.end(), 
                                      includedScene.mandelbulbs.begin(), 
                                      includedScene.mandelbulbs.end());
            scene.models.insert(scene.models.end(), 
                               includedScene.models.begin(), 
                               includedScene.models.end());

            if (scene.skyboxPath.empty())
                scene.skyboxPath = includedScene.skyboxPath;
            
            // Fusionner les lumières
            scene.pointLights.insert(scene.pointLights.end(), 
                                    includedScene.pointLights.begin(), 
                                    includedScene.pointLights.end());
            scene.directionalLights.insert(scene.directionalLights.end(), 
                                          includedScene.directionalLights.begin(), 
                                          includedScene.directionalLights.end());
            scene.ambientLights.insert(scene.ambientLights.end(), 
                                      includedScene.ambientLights.begin(), 
                                      includedScene.ambientLights.end());
        } catch (...) {
            // Pas d'inclusion ou erreur - ce n'est pas un problème
        }
        // ────────────────────────────────────────────────────────────────────

    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("JSON parsing error: ") + e.what());
    }

    return scene;
}

void SceneParser::display(const SceneData& scene)
{
    std::cout << "=== SCENE DATA ===" << std::endl;
    std::cout << "Camera: " << scene.camera.width << "x" << scene.camera.height
              << " @ (" << scene.camera.x << ", " << scene.camera.y << ", " << scene.camera.z << ")"
              << " FOV: " << scene.camera.fov << std::endl;
    std::cout << "Skybox texture: " << (scene.skyboxTexture.empty() ? "<empty>" : scene.skyboxTexture) << std::endl;
    std::cout << "Skybox filepath: " << (scene.skyboxPath.empty() ? "<empty>" : scene.skyboxPath) << std::endl;

    std::cout << "\nSpheres: " << scene.spheres.size() << std::endl;
    for (const auto& s : scene.spheres) {
        std::cout << "  - Pos: (" << s.x << ", " << s.y << ", " << s.z
                  << ") R: " << s.radius
                  << " Color: (" << s.color.r << ", " << s.color.g << ", " << s.color.b << ")" << std::endl;
    }

    std::cout << "\nPlanes: " << scene.planes.size() << std::endl;
    for (const auto& p : scene.planes) {
        std::cout << "  - Axis: " << p.axis << " Pos: " << p.position
                  << " Color: (" << p.color.r << ", " << p.color.g << ", " << p.color.b << ")" << std::endl;
    }

    std::cout << "\nCones: " << scene.cones.size() << std::endl;
    for (const auto& c : scene.cones) {
        std::cout << "  - Pos: (" << c.x << ", " << c.y << ", " << c.z
                  << ") Angle: " << c.angle << " Height: " << c.height
                  << " Color: (" << c.color.r << ", " << c.color.g << ", " << c.color.b << ")" << std::endl;
    }

    std::cout << "\nCylinders: " << scene.cylinders.size() << std::endl;
    for (const auto& c : scene.cylinders) {
        std::cout << "  - Pos: (" << c.x << ", " << c.y << ", " << c.z
                  << ") R: " << c.radius << " Height: " << c.height
                  << " Color: (" << c.color.r << ", " << c.color.g << ", " << c.color.b << ")" << std::endl;
    }

    std::cout << "\nTori: " << scene.tori.size() << std::endl;
    for (const auto& t : scene.tori) {
        std::cout << "  - Pos: (" << t.x << ", " << t.y << ", " << t.z
                  << ") Major: " << t.majorRadius << " Minor: " << t.minorRadius
                  << " Color: (" << t.color.r << ", " << t.color.g << ", " << t.color.b << ")" << std::endl;
    }

    std::cout << "\nTriangles: " << scene.triangles.size() << std::endl;
    for (const auto& t : scene.triangles) {
        std::cout << "  - A: (" << t.ax << ", " << t.ay << ", " << t.az << ")"
                  << " B: (" << t.bx << ", " << t.by << ", " << t.bz << ")"
                  << " C: (" << t.cx << ", " << t.cy << ", " << t.cz << ")"
                  << " Color: (" << t.color.r << ", " << t.color.g << ", " << t.color.b << ")" << std::endl;
    }

    std::cout << "\nMandelbulbs: " << scene.mandelbulbs.size() << std::endl;
    for (const auto& f : scene.mandelbulbs) {
        std::cout << "  - Pos: (" << f.x << ", " << f.y << ", " << f.z
                  << ") Scale: " << f.scale << " Power: " << f.power
                  << " Iterations: " << f.maxIter
                  << " Color: (" << f.color.r << ", " << f.color.g << ", " << f.color.b << ")" << std::endl;
    }

    std::cout << "\nModels: " << scene.models.size() << std::endl;
    for (const auto& m : scene.models) {
        std::cout << "  - File: " << m.filepath << " @ (" << m.x << ", " << m.y << ", " << m.z << ")"
                  << " Color: (" << m.color.r << ", " << m.color.g << ", " << m.color.b << ")" << std::endl;
    }

    std::cout << "\nAmbient: " << scene.ambientMultiplier
              << "  Diffuse: " << scene.diffuseMultiplier << std::endl;

    std::cout << "\nPoint Lights: " << scene.pointLights.size() << std::endl;
    for (const auto& l : scene.pointLights) {
        std::cout << "  - (" << l.x << ", " << l.y << ", " << l.z
                  << ") Intensity: " << l.intensity << std::endl;
    }

    std::cout << "\nDirectional Lights: " << scene.directionalLights.size() << std::endl;
    for (const auto& l : scene.directionalLights) {
        std::cout << "  - (" << l.x << ", " << l.y << ", " << l.z
                  << ") Intensity: " << l.intensity << std::endl;
    }
}
