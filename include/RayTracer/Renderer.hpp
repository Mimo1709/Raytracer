/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** Renderer
*/

#ifndef RENDERER_HPP_
#define RENDERER_HPP_

#include <memory>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>
#include "SceneParser.hpp"
#include "PrimitiveFactory.hpp"
#include "Camera.hpp"
#include "SFMLDisplay.hpp"
#include "IPrimitive.hpp"
#include "LightFactory.hpp"
#include "ILight.hpp"
#include "TextureFactory.hpp"
#include "FileWatcher.hpp"
#include "BVH.hpp"

class Renderer {
public:
    Renderer();
    ~Renderer();

    void setForceHeadless(bool force) { _forceHeadless = force; }
    void setVHSFilter(bool enable) { _vhsFilter = enable; }

    void runFromFile(const std::string& path);

private:
    struct HitInfo {
        RayTracer::IPrimitive* primitive = nullptr;
        double t = 0.0;
        Math::Point3D point;
        Math::Vector3D normal;
    };

    SceneParser _parser;
    SceneData _sceneData;
    PrimitiveFactory _factory;
    LightFactory _factorylights;
    TextureFactory _factoryTextures;
    std::unique_ptr<RayTracer::SFMLDisplay> _display = nullptr;
    std::vector<std::unique_ptr<RayTracer::IPrimitive>> _primitives;
    std::vector<std::unique_ptr<RayTracer::ILight>> _lights;
    std::vector<std::shared_ptr<RayTracer::ITexture>> _textures;
    std::unique_ptr<RayTracer::BVH> _bvh;
    std::string _scenePath;
    bool _forceHeadless = false;
    bool _vhsFilter = false;
    bool _headless = false;
    sf::Image _headlessImage;
    sf::Image _skyboxImage;
    bool _hasSkybox = false;
    std::string _skyboxPath;
    std::string _skyboxTexture;
    RayTracer::Camera _camera;
    Math::Vector3D _forward;
    Math::Vector3D _right;
    Math::Vector3D _up;
    float _ambientMultiplier = 0.2f;
    float _diffuseMultiplier = 0.8f;

    void reload();
    void loadScene(const std::string& path);
    void loadSkybox();
    void buildPrimitives();
    void buildLights();
    void buildTextures();
    void applyTextures();
    void createDisplay();
    void cleanup();
    void renderScene();
    void initCamera();
    void initLighting();
    void initRenderTarget();
    void launchRenderThreads(std::atomic<bool>& aborted);
    void monitorRendering(std::atomic<int>& finishedThreads, unsigned int numThreads, std::atomic<bool>& aborted);
    void finalizeRender(std::atomic<bool>& aborted);
    Math::Point3D computeSceneCenter() const;
    void setupCameraOrientation(const Math::Point3D& target);
    void setupCameraScreen(unsigned int width, unsigned int height);
    void logCameraInfo(const Math::Point3D& target) const;
    void renderLines(int start, int end, std::atomic<bool>& aborted);
    Math::Vector3D computePixelColor(unsigned int i, unsigned int j);
    Math::Vector3D computeAdaptiveAA(unsigned int i, unsigned int j, int aa);
    Math::Vector3D computeStandardAA(unsigned int i,  unsigned int j,  int aa);
    Math::Vector3D computeSingleSample(unsigned int i, unsigned int j);
    void writePixel(unsigned int i, unsigned int j, const Math::Vector3D& color);
    bool traceClosest(RayTracer::Ray& ray,HitInfo& hit);
    Math::Vector3D getColorForRay(const RayTracer::Ray& ray, const RayTracer::Camera& cam);
    Math::Vector3D getColorForRayRecursive(const RayTracer::Ray& ray, const RayTracer::Camera& cam, int depth);
    Math::Vector3D sampleSkybox(const Math::Vector3D& direction) const;
    void applyVHSFilter();

};

#endif /* !RENDERER_HPP_ */
