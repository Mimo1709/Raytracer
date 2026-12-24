/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** BVH - Bounding Volume Hierarchy for ray tracing optimization
*/

#ifndef BVH_HPP_
#define BVH_HPP_

#pragma once

#include <vector>
#include <memory>
#include <algorithm>
#include "../Math/Point3D.hpp"
#include "../Math/Vector3D.hpp"
#include "AABB.hpp"
#include "IPrimitive.hpp"

namespace RayTracer {

    // BVH Node structure
    struct BVHNode {
        AABB bounds;
        BVHNode* left = nullptr;
        BVHNode* right = nullptr;
        std::vector<IPrimitive*> primitives;  // Leaf node only
        bool isLeaf = false;

        ~BVHNode();
    };

    // BVH Builder and Traverser
    class BVH {
    public:
        BVH();
        ~BVH();

        // Build the BVH from a list of primitives
        void build(std::vector<IPrimitive*>& primitives);

        // Find the closest intersection along a ray
        bool traceClosest(Ray& ray, IPrimitive*& hitPrimitive, double& closestT, 
                         Math::Point3D& hitPoint, Math::Vector3D& hitNormal);

        // Check if ANY primitive is hit by the ray (for shadow tests)
        // Excludes 'self' primitive
        // Returns true as soon as any hit is found (fast early exit)
        bool rayHitsAny(const Ray& ray, IPrimitive* self, double maxDist = std::numeric_limits<double>::infinity()) const;

        // Count the number of leaf nodes (for statistics)
        size_t getLeafCount() const;

        // Count the number of nodes (for statistics)
        size_t getNodeCount() const;

    private:
        BVHNode* _root = nullptr;
        size_t _nodeCount = 0;
        size_t _leafCount = 0;

        // Recursive build function using SAH (Surface Area Heuristic)
        BVHNode* buildRecursive(std::vector<IPrimitive*>& primitives);

        // Recursive intersection test
        void intersectRecursive(BVHNode* node, Ray& ray, IPrimitive*& hitPrimitive,
                               double& closestT, Math::Point3D& hitPoint, 
                               Math::Vector3D& hitNormal);

        // Recursive "any hit" test (early exit)
        bool intersectAnyRecursive(BVHNode* node, const Ray& ray, IPrimitive* self, double maxDist) const;

        // Get bounding box for a primitive
        AABB getPrimitiveBounds(IPrimitive* primitive);

        // Cleanup recursive function
        void deleteNode(BVHNode* node);
    };

}

#endif /* !BVH_HPP_ */
