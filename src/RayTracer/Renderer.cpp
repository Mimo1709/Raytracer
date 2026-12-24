/*
** EPITECH PROJECT, 2026
** Visual Studio Live Share (Workspace)
** File description:
** Renderer
*/

#include "../../include/RayTracer/Renderer.hpp"
#include "../../include/RayTracer/Colors.hpp"
#include "../../include/RayTracer/Lighting.hpp"
#include "../../include/RayTracer/ShadowCaster.hpp"
#include "../../include/RayTracer/APrimitive.hpp"
#include "../../include/RayTracer/TextureFactory.hpp"
#include "../../include/RayTracer/ImageTexture.hpp"
#include "../../include/RayTracer/OBJLoader.hpp"
#include "../../include/RayTracer/AmbientOcclusion.hpp"
#include "../../lights/AmbientLight/AmbientLight.hpp"
#include "../../lights/PointLight/PointLight.hpp"
#include "../../lights/DirectionalLight/DirectionalLight.hpp"
#include <limits>
#include <iostream>
#include <cstdlib>
#include <cmath>
#include <thread>
#include <vector>
#include <atomic>

Renderer::Renderer()
{
}

Renderer::~Renderer()
{
    cleanup();
}

void Renderer::loadSkybox()
{
    _hasSkybox = false;
    _skyboxPath = _sceneData.skyboxPath;
    _skyboxTexture = _sceneData.skyboxTexture;

    if (_skyboxTexture == "chessboard") {
        std::cout << "[Renderer] Skybox texture activee: chessboard\n";
        return;
    }

    if (_skyboxPath.empty())
        return;

    if (!_skyboxImage.loadFromFile(_skyboxPath)) {
        std::cerr << "[Renderer] Impossible de charger la skybox: " << _skyboxPath << "\n";
        return;
    }

    _hasSkybox = true;
    std::cout << "[Renderer] Skybox chargee: " << _skyboxPath << "\n";
}

Math::Vector3D Renderer::sampleSkybox(const Math::Vector3D& direction) const
{
    if (_skyboxTexture == "chessboard") {
        Math::Vector3D dir = direction.normalize();
        constexpr double PI = 3.14159265358979323846;
        double clampedY = dir.y;
        if (clampedY < -1.0)
            clampedY = -1.0;
        if (clampedY > 1.0)
            clampedY = 1.0;

        double longitude = std::atan2(dir.z, dir.x);
        // Rotate skybox mapping by +90 degrees to correct image orientation
        longitude -= (PI / 2.0);
        double latitude = std::asin(clampedY);
        double u = 0.5 + (longitude / (2.0 * PI));
        double v = 0.5 - (latitude / PI);

        if (u < 0.0)
            u += 1.0;
        if (u > 1.0)
            u -= 1.0;
        if (v < 0.0)
            v = 0.0;
        if (v > 1.0)
            v = 1.0;

        int cellsU = static_cast<int>(u * 24.0);
        int cellsV = static_cast<int>(v * 12.0);
        bool even = ((cellsU + cellsV) % 2) == 0;
        Math::Vector3D baseA(0.92, 0.92, 0.96);
        Math::Vector3D baseB(0.25, 0.28, 0.35);
        return even ? baseA : baseB;
    }

    if (_hasSkybox) {
        Math::Vector3D dir = direction.normalize();
        constexpr double PI = 3.14159265358979323846;
        double clampedY = dir.y;
        if (clampedY < -1.0)
            clampedY = -1.0;
        if (clampedY > 1.0)
            clampedY = 1.0;

        double longitude = std::atan2(dir.z, dir.x);
        // Rotate skybox mapping by +90 degrees to correct image orientation
        longitude -= (PI / 2.0);
        double latitude = std::asin(clampedY);
        double u = 0.5 + (longitude / (2.0 * PI));
        double v = 0.5 - (latitude / PI);

        if (u < 0.0)
            u += 1.0;
        if (u > 1.0)
            u -= 1.0;
        if (v < 0.0)
            v = 0.0;
        if (v > 1.0)
            v = 1.0;

        sf::Vector2u size = _skyboxImage.getSize();
        if (size.x > 0 && size.y > 0) {
            unsigned int x = static_cast<unsigned int>(u * static_cast<double>(size.x - 1));
            unsigned int y = static_cast<unsigned int>(v * static_cast<double>(size.y - 1));
            sf::Color pixel = _skyboxImage.getPixel(x, y);
            return Math::Vector3D(pixel.r / 255.0, pixel.g / 255.0, pixel.b / 255.0);
        }
    }

    Math::Vector3D dir = direction.normalize();
    double t = (dir.y + 1.0) * 0.5;
    if (t < 0.0)
        t = 0.0;
    if (t > 1.0)
        t = 1.0;

    Math::Vector3D horizon(0.72, 0.86, 0.98);
    Math::Vector3D zenith(0.18, 0.42, 0.82);
    Math::Vector3D ground(0.55, 0.72, 0.88);

    Math::Vector3D sky = ground * (1.0 - t) + zenith * t;

    double sunDot = dir.dot(Math::Vector3D(0.35, 0.75, 0.58));
    if (sunDot < 0.0)
        sunDot = 0.0;
    double sunGlow = std::pow(sunDot, 180.0);
    sky += Math::Vector3D(1.0, 0.92, 0.72) * sunGlow * 1.2;

    double horizonBand = 1.0 - std::fabs(dir.y);
    if (horizonBand < 0.0)
        horizonBand = 0.0;
    sky = sky * 0.75 + horizon * (0.25 * horizonBand);

    auto clamp = [](double v) { return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v); };
    return Math::Vector3D(clamp(sky.x), clamp(sky.y), clamp(sky.z));
}

void Renderer::reload()
{
    std::cerr << "[Renderer] Rechargement de " << _scenePath << "\n";

    try {
        loadScene(_scenePath);
        buildPrimitives();
        buildLights();
        buildTextures();
        applyTextures();
        renderScene();
    } catch (const std::exception& e) {
        std::cerr << "[Renderer] Erreur au rechargement : " << e.what() << "\n";
    }
}

void Renderer::runFromFile(const std::string& path)
{
    _scenePath = path;

    loadScene(path);
    createDisplay();
    buildPrimitives();
    buildLights();
    buildTextures();
    applyTextures();
    renderScene();

    if (_display && _display->isOpen()) {
        std::atomic<bool> needReload(false);

        FileWatcher watcher(path, [&]() {
            std::cerr << "[FileWatcher] Changement détecté — rechargement...\n";
            needReload = true;
        });
        watcher.start();

        while (_display && _display->isOpen()) {

            if (needReload) {
                needReload = false;
                reload();
            }

            if (!_display->refresh())
                break;

            std::this_thread::sleep_for(std::chrono::milliseconds(16));
        }

        watcher.stop();
    }

    cleanup();
}

void Renderer::loadScene(const std::string& path)
{
    _sceneData = _parser.parse(path);
    _parser.display(_sceneData);
    loadSkybox();
}

void Renderer::buildPrimitives()
{
    _primitives.clear();  // smart pointers auto-cleanup

    auto toColor = [](const auto& c) {
        return Math::Vector3D(c.r / 255.0, c.g / 255.0, c.b / 255.0);
    };

    for (const auto& s : _sceneData.spheres) {
        _primitives.push_back(std::unique_ptr<RayTracer::IPrimitive>(_factory.CreateSphere({s.x, s.y, s.z}, s.radius, toColor(s.color))));
    }

    for (const auto& p : _sceneData.planes) {
        _primitives.push_back(std::unique_ptr<RayTracer::IPrimitive>(_factory.CreatePlane(p.axis, p.position, toColor(p.color))));
    }

    for (const auto& c : _sceneData.cones) {
        _primitives.push_back(std::unique_ptr<RayTracer::IPrimitive>(_factory.CreateCone({c.x, c.y, c.z}, c.angle, c.height, toColor(c.color), c.rx, c.ry, c.rz)));
    }

    for (const auto& c : _sceneData.cylinders) {
        _primitives.push_back(std::unique_ptr<RayTracer::IPrimitive>(_factory.CreateCylinder({c.x, c.y, c.z}, c.radius, c.height, toColor(c.color), c.rx, c.ry, c.rz)));
    }

    for (const auto& t : _sceneData.tori) {
        _primitives.push_back(std::unique_ptr<RayTracer::IPrimitive>(_factory.CreateTorus({t.x, t.y, t.z}, t.majorRadius, t.minorRadius, toColor(t.color))));
    }

    for (const auto& t : _sceneData.triangles) {
        _primitives.push_back(std::unique_ptr<RayTracer::IPrimitive>(_factory.CreateTriangle(
            {t.ax, t.ay, t.az},
            {t.bx, t.by, t.bz},
            {t.cx, t.cy, t.cz},
            toColor(t.color)
        )));
    }

    for (const auto& m : _sceneData.mandelbulbs) {
        _primitives.push_back(std::unique_ptr<RayTracer::IPrimitive>(_factory.CreateMandelbulb({m.x, m.y, m.z}, m.scale, toColor(m.color), m.power, m.maxIter)));
    }

    for (const auto& m : _sceneData.models) {
        try {
            std::cout << "[DEBUG] Loading model: " << m.filepath << " at pos(" << m.x << ", " << m.y << ", " << m.z << ") scale=" << m.scale << std::endl;
            RayTracer::OBJModel objModel = RayTracer::OBJLoader::loadOBJ(m.filepath, Math::Vector3D(m.color.r / 255.0, m.color.g / 255.0, m.color.b / 255.0));

            std::vector<RayTracer::IPrimitive*> triangles = RayTracer::OBJLoader::createTriangles(objModel, &_factory, m.x, m.y, m.z, m.scale, m.rx, m.ry, m.rz);
            std::cout << "[DEBUG] Adding " << triangles.size() << " triangles to primitives" << std::endl;
            for (auto* tri : triangles) {
                _primitives.push_back(std::unique_ptr<RayTracer::IPrimitive>(tri));
            }
        } catch (const std::exception& e) {
            std::cerr << "Error loading model " << m.filepath << ": " << e.what() << std::endl;
        }
    }

    // Build BVH for acceleration - convert unique_ptr vector to raw pointer vector for BVH
    std::cout << "[Renderer] Building BVH with " << _primitives.size() << " primitives...\n";    _bvh = std::make_unique<RayTracer::BVH>();    std::vector<RayTracer::IPrimitive*> rawPrimitives;
    for (auto& prim : _primitives) {
        rawPrimitives.push_back(prim.get());
    }
    _bvh->build(rawPrimitives);
    std::cout << "[Renderer] BVH built: " << _bvh->getNodeCount() << " nodes, " 
              << _bvh->getLeafCount() << " leaves\n";
}

void Renderer::buildLights()
{
    _lights.clear();  // smart pointers auto-cleanup

    if (_sceneData.ambientLights.empty()) {
        _lights.push_back(std::unique_ptr<RayTracer::ILight>(_factorylights.CreateAmbient(1.0, Math::Vector3D(1.0, 1.0, 1.0))));
    }

    for (const auto& a : _sceneData.ambientLights) {
        Math::Vector3D color(a.color.r / 255.0, a.color.g / 255.0, a.color.b / 255.0);
        _lights.push_back(std::unique_ptr<RayTracer::ILight>(_factorylights.CreateAmbient(a.intensity, color)));
    }

    for (const auto& d : _sceneData.directionalLights) {
        Math::Vector3D color(d.color.r / 255.0, d.color.g / 255.0, d.color.b / 255.0);
        Math::Vector3D direction(d.x, d.y, d.z);
        _lights.push_back(std::unique_ptr<RayTracer::ILight>(_factorylights.CreateDirectional(d.intensity, color, direction)));
    }

    for (const auto& p : _sceneData.pointLights) {
        Math::Vector3D color(p.color.r / 255.0, p.color.g / 255.0, p.color.b / 255.0);
        Math::Point3D position(p.x, p.y, p.z);
        _lights.push_back(std::unique_ptr<RayTracer::ILight>(_factorylights.CreatePoint(p.intensity, color, position)));
    }
}

void Renderer::buildTextures()
{
    _textures.clear();  // shared_ptr cleanup auto-handled

    Math::Vector3D white(1.0, 1.0, 1.0);
    Math::Vector3D black(0.0, 0.0, 0.0);
    RayTracer::ITexture* chessboard = _factoryTextures.CreateChessboard(white, black, 0.5);

    if (chessboard) {
        _textures.push_back(std::shared_ptr<RayTracer::ITexture>(chessboard));
    }

    RayTracer::ITexture* reflection = _factoryTextures.CreateReflection(0.8);
    if (reflection) {
        _textures.push_back(std::shared_ptr<RayTracer::ITexture>(reflection));
    }
}

void Renderer::applyTextures()
{
    if (_textures.empty())
        return;

    RayTracer::ITexture* chessboard = _textures[0].get();
    RayTracer::ITexture* reflection = (_textures.size() > 1) ? _textures[1].get() : nullptr;

    for (size_t i = 0; i < _sceneData.spheres.size() && i < _primitives.size(); ++i) {
        RayTracer::APrimitive* aprim = dynamic_cast<RayTracer::APrimitive*>(_primitives[i].get());
        if (!aprim) continue;
        // If texture is a known name
        if (_sceneData.spheres[i].texture == "chessboard" && chessboard) {
            aprim->setTexture(chessboard);
        } else if (_sceneData.spheres[i].texture == "reflection" && reflection) {
            aprim->setTexture(reflection);
        } else if (!_sceneData.spheres[i].texture.empty()) {
            // Treat as image path
            auto img = std::make_shared<ImageTexture>(_sceneData.spheres[i].texture);
            if (img->isValid()) {
                _textures.push_back(img);
                aprim->setTexture(img.get());
            }
            // img auto-deletes if not added to _textures
        }
    }

    size_t primitiveIndex = _sceneData.spheres.size();
    for (size_t i = 0; i < _sceneData.planes.size(); ++i, ++primitiveIndex) {
        if (primitiveIndex < _primitives.size()) {
            RayTracer::APrimitive* aprim = dynamic_cast<RayTracer::APrimitive*>(_primitives[primitiveIndex].get());
            if (!aprim) continue;
            if (_sceneData.planes[i].texture == "chessboard" && chessboard)
                aprim->setTexture(chessboard);
            else if (_sceneData.planes[i].texture == "reflection" && reflection)
                aprim->setTexture(reflection);
            else if (!_sceneData.planes[i].texture.empty()) {
                auto img = std::make_shared<ImageTexture>(_sceneData.planes[i].texture);
                if (img->isValid()) {
                    _textures.push_back(img);
                    aprim->setTexture(img.get());
                }
            }
        }
    }

    for (size_t i = 0; i < _sceneData.cones.size(); ++i, ++primitiveIndex) {
        if (primitiveIndex < _primitives.size()) {
            RayTracer::APrimitive* aprim = dynamic_cast<RayTracer::APrimitive*>(_primitives[primitiveIndex].get());
            if (!aprim)
                continue;
            if (_sceneData.cones[i].texture == "chessboard" && chessboard)
                aprim->setTexture(chessboard);
            else if (_sceneData.cones[i].texture == "reflection" && reflection)
                aprim->setTexture(reflection);
            else if (!_sceneData.cones[i].texture.empty()) {
                auto img = std::make_shared<ImageTexture>(_sceneData.cones[i].texture);
                if (img->isValid()) {
                    _textures.push_back(img);
                    aprim->setTexture(img.get());
                }
            }
        }
    }

    for (size_t i = 0; i < _sceneData.cylinders.size(); ++i, ++primitiveIndex) {
        if (primitiveIndex < _primitives.size()) {
            RayTracer::APrimitive* aprim = dynamic_cast<RayTracer::APrimitive*>(_primitives[primitiveIndex].get());
            if (!aprim)
                continue;
            if (_sceneData.cylinders[i].texture == "chessboard" && chessboard)
                aprim->setTexture(chessboard);
            else if (_sceneData.cylinders[i].texture == "reflection" && reflection)
                aprim->setTexture(reflection);
            else if (!_sceneData.cylinders[i].texture.empty()) {
                auto img = std::make_shared<ImageTexture>(_sceneData.cylinders[i].texture);
                if (img->isValid()) {
                    _textures.push_back(img);
                    aprim->setTexture(img.get());
                }
            }
        }
    }

    for (size_t i = 0; i < _sceneData.triangles.size(); ++i, ++primitiveIndex) {
        if (primitiveIndex < _primitives.size()) {
            RayTracer::APrimitive* aprim = dynamic_cast<RayTracer::APrimitive*>(_primitives[primitiveIndex].get());
            if (!aprim)
                continue;
            if (_sceneData.triangles[i].texture == "chessboard" && chessboard)
                aprim->setTexture(chessboard);
            else if (_sceneData.triangles[i].texture == "reflection" && reflection)
                aprim->setTexture(reflection);
            else if (!_sceneData.triangles[i].texture.empty()) {
                auto img = std::make_shared<ImageTexture>(_sceneData.triangles[i].texture);
                if (img->isValid()) {
                    _textures.push_back(img);
                    aprim->setTexture(img.get());
                }
            }
        }
    }

    for (size_t i = 0; i < _sceneData.mandelbulbs.size(); ++i, ++primitiveIndex) {
        if (primitiveIndex < _primitives.size()) {
            RayTracer::APrimitive* aprim = dynamic_cast<RayTracer::APrimitive*>(_primitives[primitiveIndex].get());
            if (!aprim)
                continue;
            if (_sceneData.mandelbulbs[i].texture == "chessboard" && chessboard)
                aprim->setTexture(chessboard);
            else if (_sceneData.mandelbulbs[i].texture == "reflection" && reflection)
                aprim->setTexture(reflection);
            else if (!_sceneData.mandelbulbs[i].texture.empty()) {
                auto img = std::make_shared<ImageTexture>(_sceneData.mandelbulbs[i].texture);
                if (img->isValid()) {
                    _textures.push_back(img);
                    aprim->setTexture(img.get());
                }
            }
        }
    }
}

void Renderer::createDisplay()
{
    if (_forceHeadless) {
        std::cout << "Rendering to PNG without SFML window\n";
        _display = nullptr;
        return;
    }

    const unsigned int w = static_cast<unsigned int>(_sceneData.camera.width);
    const unsigned int h = static_cast<unsigned int>(_sceneData.camera.height);

    _display = std::make_unique<RayTracer::SFMLDisplay>(w, h, "Raytracer");
}

bool Renderer::traceClosest(RayTracer::Ray& ray, HitInfo& hit)
{
    RayTracer::IPrimitive* hitPrimitive = nullptr;
    double closestT = std::numeric_limits<double>::infinity();
    Math::Point3D hitPoint;
    Math::Vector3D hitNormal;

    // Use BVH for accelerated ray tracing
    bool found = _bvh->traceClosest(ray, hitPrimitive, closestT, hitPoint, hitNormal);

    if (found) {
        hit.primitive = hitPrimitive;
        hit.t = closestT;
        hit.point = hitPoint;
        hit.normal = hitNormal;
    }

    return found;
}

Math::Vector3D Renderer::getColorForRay(const RayTracer::Ray& ray, const RayTracer::Camera& cam)
{
    return getColorForRayRecursive(ray, cam, 0);
}

Math::Vector3D Renderer::getColorForRayRecursive(const RayTracer::Ray& ray, const RayTracer::Camera& cam, int depth)
{
    const int MAX_REFLECTION_DEPTH = 3;

    HitInfo hit;
    float ambientMultiplier = _sceneData.ambientMultiplier;
    float diffuseMultiplier = _sceneData.diffuseMultiplier;

    if (ambientMultiplier == 0.0f && diffuseMultiplier == 0.0f) {
        ambientMultiplier = 0.2f;
        diffuseMultiplier = 0.8f;
    }

    RayTracer::Ray rayCopy = ray;
    if (!traceClosest(rayCopy, hit))
        return sampleSkybox(ray.direction);

    Math::Vector3D finalColor(0, 0, 0);
    Math::Vector3D primitiveColor = hit.primitive->getColor();

    RayTracer::ITexture* texture = dynamic_cast<RayTracer::APrimitive*>(hit.primitive)->getTexture();
    std::pair<double, double> uv = hit.primitive->getUV(hit.point);
    double tex_u = uv.first;
    double tex_v = uv.second;

    // ── Ambient Occlusion ────────────────────────────────────────────────────
    // aoSamples and aoMaxDist can be exposed in your scene config later
    int    aoSamples = _sceneData.aoSamples > 0 ? _sceneData.aoSamples : 32;
    double aoMaxDist = _sceneData.aoMaxDist  > 0 ? _sceneData.aoMaxDist : 5.0;
    double aoFactor  = 1.0;

    if (_sceneData.ambientOcclusion) {
        aoFactor = RayTracer::computeAO(
            hit.point,
            hit.normal,
            hit.primitive,
            *_bvh,
            aoSamples,
            aoMaxDist
        );
    }
    // ────────────────────────────────────────────────────────────────────────

    for (const auto& light_ptr : _lights) {
        RayTracer::ILight* light = light_ptr.get();
        if (auto* al = dynamic_cast<RayTracer::AmbientLight*>(light)) {
            Math::Vector3D ambientContrib;
            if (texture)
                ambientContrib = computeAmbientWithTexture(texture, hit.point, tex_u, tex_v, *al);
            else
                ambientContrib = computeAmbient(primitiveColor, *al);

            // AO only darkens the ambient term
            finalColor += ambientContrib * ambientMultiplier * aoFactor;

        } else if (auto* pl = dynamic_cast<RayTracer::PointLight*>(light)) {
            if (!RayTracer::isInShadow(hit.point, pl->getPosition(), hit.primitive, *_bvh)) {
                if (texture)
                    finalColor += computePhongLightingWithTexture(texture, hit.point, tex_u, tex_v, hit.normal, hit.point, cam.origin, *pl, 32.0) * diffuseMultiplier;
                else
                    finalColor += computePhongLighting(primitiveColor, hit.normal, hit.point, cam.origin, *pl, 32.0) * diffuseMultiplier;
            }
        } else if (auto* dl = dynamic_cast<RayTracer::DirectionalLight*>(light)) {
            Math::Point3D shadowTarget = hit.point + (dl->getDir() * -10000.0);
            if (!RayTracer::isInShadow(hit.point, shadowTarget, hit.primitive, *_bvh)) {
                if (texture)
                    finalColor += computeDirectionalLightingWithTexture(texture, hit.point, tex_u, tex_v, hit.normal, hit.point, cam.origin, *dl) * diffuseMultiplier;
                else
                    finalColor += computeDirectionalLighting(primitiveColor, hit.normal, hit.point, cam.origin, *dl) * diffuseMultiplier;
            }
        }
    }

    // ── Reflection (Mirroir) ─────────────────────────────────────────────────
    // Si la texture est une réflexion et qu'on n'a pas atteint la profondeur max
    if (texture && depth < MAX_REFLECTION_DEPTH) {
        RayTracer::APrimitive* aprim = dynamic_cast<RayTracer::APrimitive*>(hit.primitive);
        if (aprim && aprim->getTexture()) {
            // Vérifier si c'est une texture de réflexion en la comparant avec celle du système
            RayTracer::ITexture* reflectionTexture = (_textures.size() > 1) ? _textures[1].get() : nullptr;
            
            if (texture == reflectionTexture) {
                // Calculer le rayon réfléchi: r = d - 2(d·n)n
                // Use the actual incoming ray direction for correct reflections (works for recursive rays)
                Math::Vector3D incidentDir = ray.direction.normalize();
                Math::Vector3D reflectedDir = incidentDir - hit.normal * (2.0 * incidentDir.dot(hit.normal));
                reflectedDir = reflectedDir.normalize();
                
                // Créer un nouveau rayon depuis le point d'intersection
                RayTracer::Ray reflectedRay;
                reflectedRay.origin = hit.point + hit.normal * 0.001; // Offset pour éviter l'auto-intersection
                reflectedRay.direction = reflectedDir;
                
                // Tracer le rayon réfléchi récursivement
                Math::Vector3D reflectedColor = getColorForRayRecursive(reflectedRay, cam, depth + 1);
                
                // Mélanger la couleur directe avec la couleur réfléchie
                // La reflectivity contrôle l'intensité de la réflexion
                double reflectivity = 0.6;
                finalColor = finalColor * (1.0 - reflectivity) + reflectedColor * reflectivity;
            }
        }
    }
    // ────────────────────────────────────────────────────────────────────────

    return finalColor;
}

void Renderer::renderScene()
{
    initCamera();
    initLighting();
    initRenderTarget();

    std::atomic<bool> aborted(false);
    launchRenderThreads(aborted);
    finalizeRender(aborted);
}

void Renderer::initCamera()
{
    const unsigned int width = static_cast<unsigned int>(_sceneData.camera.width);
    const unsigned int height = static_cast<unsigned int>(_sceneData.camera.height);

    std::cerr << "Rendering scene (" << width << "x" << height << ")..." << std::endl;

    _camera.width = static_cast<int>(width);
    _camera.height = static_cast<int>(height);

    _camera.origin = Math::Point3D(
        _sceneData.camera.x,
        _sceneData.camera.y,
        _sceneData.camera.z
    );

    // Looks at the "target" of the scene file if there is one, else at the center of the scene
    Math::Point3D target = _sceneData.camera.hasTarget
        ? Math::Point3D(_sceneData.camera.tx, _sceneData.camera.ty, _sceneData.camera.tz)
        : computeSceneCenter();
    setupCameraOrientation(target);
    setupCameraScreen(width, height);
    logCameraInfo(target);
}

Math::Point3D Renderer::computeSceneCenter() const
{
    Math::Vector3D centerSum(0.0, 0.0, 0.0);
    std::size_t count = 0;

    auto accumulate = [&](double x, double y, double z) {
        centerSum += Math::Vector3D(x, y, z);
        ++count;
    };

    for (const auto& s : _sceneData.spheres)
        accumulate(s.x, s.y, s.z);

    for (const auto& c : _sceneData.cones)
        accumulate(c.x, c.y, c.z);

    for (const auto& c : _sceneData.cylinders)
        accumulate(c.x, c.y, c.z);

    for (const auto& m : _sceneData.models)
        accumulate(m.x, m.y, m.z);

    if (count == 0) {
        return Math::Point3D(
            _camera.origin.x,
            _camera.origin.y + 1.0,
            _camera.origin.z
        );
    }

    return Math::Point3D(
        centerSum.x / static_cast<double>(count),
        centerSum.y / static_cast<double>(count),
        centerSum.z / static_cast<double>(count)
    );
}

void Renderer::setupCameraOrientation(const Math::Point3D& target)
{
    _forward = (target - _camera.origin).normalize();

    if (_forward.length() < 0.01) {
        _forward = Math::Vector3D(0.0, 1.0, 0.0);
    }

    _up = Math::Vector3D(0.0, 0.0, 1.0);

    if (std::abs(_forward.dot(_up)) > 0.9) {
        _up = Math::Vector3D(1.0, 0.0, 0.0);
    }

    _right = _forward.cross(_up).normalize();
    _up = _right.cross(_forward).normalize();
}

void Renderer::setupCameraScreen(unsigned int width, unsigned int height)
{
    double screenDistance = 100.0;
    Math::Point3D screenCenter = _camera.origin + (_forward * screenDistance);
    double fovRad = _sceneData.camera.fov * M_PI / 180.0;
    double halfW = screenDistance * std::tan(fovRad / 2.0);
    double halfH = halfW * static_cast<double>(height) / static_cast<double>(width);
    Math::Point3D origin = screenCenter + (_right * -halfW) + (_up * -halfH);
    Math::Vector3D u = _right * (2.0 * halfW);
    Math::Vector3D v = _up * (2.0 * halfH);

    _camera.screen = Math::Rectangle3D(origin, u, v);
}

void Renderer::logCameraInfo(const Math::Point3D& target) const
{
    std::cerr << "Camera at (" << _camera.origin.x << ", " << _camera.origin.y << ", " << _camera.origin.z << ")" << std::endl;
    std::cerr << "Looking at (" << target.x << ", " << target.y << ", " << target.z << ")" << std::endl;
    std::cerr << "Forward: (" << _forward.x << ", " << _forward.y << ", " << _forward.z << ")" << std::endl;
}

void Renderer::initLighting()
{
    _ambientMultiplier = _sceneData.ambientMultiplier;
    _diffuseMultiplier = _sceneData.diffuseMultiplier;

    if (_ambientMultiplier == 0.0f && _diffuseMultiplier == 0.0f) {
        _ambientMultiplier = 0.2f;
        _diffuseMultiplier = 0.8f;
    }
}

void Renderer::initRenderTarget()
{
    _headless = !_display;

    if (_headless) {
        _headlessImage.create(_camera.width,_camera.height,sf::Color::Black);
    }
}

void Renderer::launchRenderThreads(std::atomic<bool>& aborted)
{
    unsigned int numThreads = std::thread::hardware_concurrency();

    if (numThreads == 0)
        numThreads = 1;

    std::vector<std::thread> threads;
    std::atomic<int> finishedThreads(0);
    int linesPerThread = _camera.height / static_cast<int>(numThreads);

    for (unsigned int t = 0; t < numThreads; ++t) {
        int start = _camera.height - 1 - static_cast<int>(t) * linesPerThread;
        int end = (t == numThreads - 1) ? 0 : (_camera.height - static_cast<int>(t + 1) * linesPerThread);

        threads.emplace_back([&, start, end]() {
            renderLines(start, end, aborted);
            finishedThreads++;
        });
    }

    monitorRendering(finishedThreads, numThreads, aborted );

    for (auto& th : threads) {
        if (th.joinable())
            th.join();
    }
}

void Renderer::monitorRendering(std::atomic<int>& finishedThreads, unsigned int numThreads, std::atomic<bool>& aborted)
{
    while (finishedThreads < static_cast<int>(numThreads) && !aborted) {
        if (!_headless && _display) {
            if (!_display->refresh()) {
                aborted = true;
            }
        }

        std::this_thread::sleep_for(
            std::chrono::milliseconds(50)
        );
    }
}

void Renderer::renderLines(int start, int end, std::atomic<bool>& aborted)
{
    for (int j = start; j >= end && !aborted; --j) {
        for (unsigned int i = 0; i < static_cast<unsigned int>(_camera.width); ++i) {
            Math::Vector3D color = computePixelColor(i, j);
            writePixel(i, j, color);
        }
    }
}

Math::Vector3D Renderer::computePixelColor(unsigned int i, unsigned int j)
{
    int aa = std::max(1, _sceneData.camera.antialiasing);
    bool adaptive = _sceneData.camera.adaptive;

    if (adaptive && aa > 1) {
        return computeAdaptiveAA(i, j, aa);
    }

    if (aa > 1) {
        return computeStandardAA(i, j, aa);
    }

    return computeSingleSample(i, j);
}

Math::Vector3D Renderer::computeAdaptiveAA(unsigned int i, unsigned int j, int aa)
{
    std::vector<Math::Vector3D> corners;

    for (int sj = 0; sj <= 1; ++sj) {
        for (int si = 0; si <= 1; ++si) {
            double u = (static_cast<double>(i) + si) / static_cast<double>(_camera.width);
            double v = (static_cast<double>(j) + sj) / static_cast<double>(_camera.height);

            corners.push_back(getColorForRay( _camera.ray(u, v), _camera ) );
        }
    }

    bool needSubdivide = false;

    for (size_t k = 1; k < corners.size(); ++k) {
        if ((corners[0] - corners[k]).length() > 0.02) {
            needSubdivide = true;
            break;
        }
    }

    Math::Vector3D color(0, 0, 0);

    if (needSubdivide) {
        for (int sj = 0; sj < aa; ++sj) {
            for (int si = 0; si < aa; ++si) {
                double jitter_u = (static_cast<double>(rand()) / RAND_MAX - 0.5) / aa;
                double jitter_v = (static_cast<double>(rand()) / RAND_MAX - 0.5) / aa;
                double u = (static_cast<double>(i) + (si + 0.5) / aa + jitter_u ) / static_cast<double>(_camera.width);
                double v = (static_cast<double>(j) + (sj + 0.5) / aa + jitter_v ) / static_cast<double>(_camera.height);

                color += getColorForRay(_camera.ray(u, v), _camera );
            }
        }
        color = color / static_cast<double>(aa * aa);
    } else {
        for (const auto& c : corners) {
            color += c;
        }
        color = color / 4.0;
    }
    return color;
}

Math::Vector3D Renderer::computeStandardAA(unsigned int i, unsigned int j, int aa)
{
    Math::Vector3D color(0, 0, 0);

    for (int sj = 0; sj < aa; ++sj) {
        for (int si = 0; si < aa; ++si) {
            double u = (static_cast<double>(i) + (si + 0.5) / aa ) / static_cast<double>(_camera.width);
            double v = (static_cast<double>(j) + (sj + 0.5) / aa ) / static_cast<double>(_camera.height);

            color += getColorForRay(_camera.ray(u, v), _camera );
        }
    }
    return color / static_cast<double>(aa * aa);
}

Math::Vector3D Renderer::computeSingleSample(unsigned int i, unsigned int j)
{
    double u = (static_cast<double>(i) + 0.5) / static_cast<double>(_camera.width);
    double v = (static_cast<double>(j) + 0.5) / static_cast<double>(_camera.height);

    return getColorForRay(_camera.ray(u, v), _camera );
}

void Renderer::writePixel(unsigned int i, unsigned int j, const Math::Vector3D& color)
{
    auto clamp = [](double v) -> sf::Uint8 {
        v = std::clamp(v, 0.0, 1.0);
        return static_cast<sf::Uint8>(v * 255.99);
    };

    unsigned int y = static_cast<unsigned int>(_camera.height) - 1 - j;

    if (_headless) {
        _headlessImage.setPixel(i, y, sf::Color( clamp(color.x), clamp(color.y), clamp(color.z) ) );
    } else if (_display) {
        _display->setPixel(i, y, color);
    }
}

void Renderer::finalizeRender(std::atomic<bool>& aborted)
{
    if (_headless) {
        if (!_headlessImage.saveToFile("output.png")) {
            std::cerr << "Error: Failed to save output.png" << std::endl;
        } else {
            std::cerr << "Saved output.png" << std::endl;
        }
    } else if (_display && !aborted) {
        _display->saveToFile("output.png");
        std::cerr << "Saved output.png" << std::endl;
    }
}

void Renderer::cleanup()
{
    _primitives.clear();  // unique_ptr auto-cleanup
    _lights.clear();      // unique_ptr auto-cleanup
    _textures.clear();    // shared_ptr auto-cleanup
    _bvh.reset();         // unique_ptr auto-cleanup
    _display.reset();
}
