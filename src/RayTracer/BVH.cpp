/*
** EPITECH PROJECT, 2026
** G-OOP-400-MAR-4-1-raytracer-1
** File description:
** BVH Implementation
*/

#include "../../include/RayTracer/BVH.hpp"
#include "../../include/RayTracer/Ray.hpp"
#include <cmath>
#include <limits>

using namespace RayTracer;

// ──────────────────────────────────────────────────────────────────────────────
// BVHNode Implementation
// ──────────────────────────────────────────────────────────────────────────────

BVHNode::~BVHNode()
{
    delete left;
    delete right;
}

// ──────────────────────────────────────────────────────────────────────────────
// BVH Implementation
// ──────────────────────────────────────────────────────────────────────────────

BVH::BVH()
    : _root(nullptr), _nodeCount(0), _leafCount(0)
{
}

BVH::~BVH()
{
    deleteNode(_root);
}

void BVH::deleteNode(BVHNode* node)
{
    if (node) {
        delete node;
    }
}

void BVH::build(std::vector<IPrimitive*>& primitives)
{
    deleteNode(_root);
    _root = nullptr;
    _nodeCount = 0;
    _leafCount = 0;

    if (primitives.empty())
        return;

    std::vector<IPrimitive*> prims = primitives;
    _root = buildRecursive(prims);
}

BVHNode* BVH::buildRecursive(std::vector<IPrimitive*>& primitives)
{
    BVHNode* node = new BVHNode();
    _nodeCount++;

    // Calculate bounds for all primitives
    node->bounds = AABB();
    for (auto* prim : primitives) {
        AABB primBounds = getPrimitiveBounds(prim);
        node->bounds.expand(primBounds);
    }

    // If we have few enough primitives, make this a leaf node
    const size_t MAX_PRIMS_PER_LEAF = 4;
    if (primitives.size() <= MAX_PRIMS_PER_LEAF) {
        node->primitives = primitives;
        node->isLeaf = true;
        _leafCount++;
        return node;
    }

    // Find the axis with the largest extent
    int axis = node->bounds.longestAxis();

    // Sort primitives along the chosen axis
    std::sort(primitives.begin(), primitives.end(),
        [this, axis](IPrimitive* a, IPrimitive* b) {
            AABB aaBounds = getPrimitiveBounds(a);
            AABB bBounds = getPrimitiveBounds(b);
            double aCenter = (axis == 0) ? aaBounds.center().x :
                            (axis == 1) ? aaBounds.center().y : aaBounds.center().z;
            double bCenter = (axis == 0) ? bBounds.center().x :
                            (axis == 1) ? bBounds.center().y : bBounds.center().z;
            return aCenter < bCenter;
        });

    // Split in the middle
    size_t mid = primitives.size() / 2;

    std::vector<IPrimitive*> leftPrims(primitives.begin(), primitives.begin() + mid);
    std::vector<IPrimitive*> rightPrims(primitives.begin() + mid, primitives.end());

    if (leftPrims.size() > 0)
        node->left = buildRecursive(leftPrims);
    if (rightPrims.size() > 0)
        node->right = buildRecursive(rightPrims);

    return node;
}

AABB BVH::getPrimitiveBounds(IPrimitive* primitive)
{
    if (!primitive)
        return AABB();
    
    return primitive->getBounds();
}

bool BVH::traceClosest(Ray& ray, IPrimitive*& hitPrimitive, double& closestT,
                       Math::Point3D& hitPoint, Math::Vector3D& hitNormal)
{
    if (!_root)
        return false;

    hitPrimitive = nullptr;
    closestT = std::numeric_limits<double>::infinity();
    hitPoint = Math::Point3D();
    hitNormal = Math::Vector3D();

    intersectRecursive(_root, ray, hitPrimitive, closestT, hitPoint, hitNormal);

    return hitPrimitive != nullptr;
}

void BVH::intersectRecursive(BVHNode* node, Ray& ray, IPrimitive*& hitPrimitive,
                            double& closestT, Math::Point3D& hitPoint,
                            Math::Vector3D& hitNormal)
{
    if (!node || !node->bounds.rayIntersects(ray))
        return;

    // If it's a leaf node, test all primitives
    if (node->isLeaf) {
        for (auto* primitive : node->primitives) {
            if (!primitive)
                continue;

            if (!primitive->hits(ray))
                continue;

            double t = ray.t;
            if (t <= 0.0 || t >= closestT)
                continue;

            closestT = t;
            hitPrimitive = primitive;
            hitPoint = ray.at(t);
            hitNormal = ray.hitNormal;
        }
        return;
    }

    // Recursively test left and right children
    if (node->left)
        intersectRecursive(node->left, ray, hitPrimitive, closestT, hitPoint, hitNormal);
    if (node->right)
        intersectRecursive(node->right, ray, hitPrimitive, closestT, hitPoint, hitNormal);
}

bool BVH::intersectAnyRecursive(BVHNode* node, const Ray& ray, IPrimitive* self, double maxDist) const
{
    if (!node)
        return false;

    // Create a non-const copy of ray for intersection test
    Ray rayTest = ray;

    if (!node->bounds.rayIntersects(rayTest))
        return false;

    // If it's a leaf node, test all primitives
    if (node->isLeaf) {
        for (auto* primitive : node->primitives) {
            if (!primitive || primitive == self)
                continue;

            Ray testRay = ray;
            if (!primitive->hits(testRay))
                continue;

            double t = testRay.t;
            if (t > 1e-4 && t < maxDist)
                return true;  // Early exit on first hit
        }
        return false;
    }

    // Recursively test left and right children
    if (node->left && intersectAnyRecursive(node->left, ray, self, maxDist))
        return true;
    if (node->right && intersectAnyRecursive(node->right, ray, self, maxDist))
        return true;

    return false;
}

size_t BVH::getLeafCount() const
{
    return _leafCount;
}

size_t BVH::getNodeCount() const
{
    return _nodeCount;
}

bool BVH::rayHitsAny(const Ray& ray, IPrimitive* self, double maxDist) const
{
    if (!_root)
        return false;

    return intersectAnyRecursive(_root, ray, self, maxDist);
}
