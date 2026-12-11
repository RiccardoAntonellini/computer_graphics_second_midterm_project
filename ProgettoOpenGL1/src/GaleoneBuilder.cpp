#include "GaleoneBuilder.h"
#include "GaleoneMaterials.h"
#include "ObjLoader.h"
#include <exception>
#include <iostream>

std::size_t addShapePart(BuildContext& ctx, std::size_t objectId, std::size_t geometry,
    const std::string& name, const Paint& paint) {
    const std::size_t part = ctx.scene.addPart(objectId, geometry, name);
    applyPaint(ctx.scene.object(objectId).instances[part], paint);
    return part;
}

std::size_t addDecor(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size, const Paint& paint) {
    const Geometry& g = ctx.scene.geometry(ctx.geo.cube);
    const glm::vec3 extent = g.boundsMax() - g.boundsMin();
    const glm::vec3 localCenter = 0.5f * (g.boundsMax() + g.boundsMin());
    const glm::vec3 scale = size / extent;

    const std::size_t id = ctx.scene.addObject(name);
    const std::size_t part = addShapePart(ctx, id, ctx.geo.cube, name, paint);
    ctx.scene.object(id).instances[part].setTRS(center - scale * localCenter,
        glm::vec3(0.0f), scale);

    return id;
}

std::size_t addSolid(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size, const Paint& paint) {
    const std::size_t id = addDecor(ctx, name, center, size, paint);
    ctx.collisions.addObject(ctx.scene, id);

    return id;
}

void addStepPyramid(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, const glm::vec3& baseSize,
    int levels, float shrink, const Paint& paint,
    float direction, bool solid) {
    glm::vec3 center = baseCenter;
    glm::vec3 size = baseSize;
    for (int i = 0; i < levels; ++i) {
        const std::string levelName = name + " " + std::to_string(i + 1);
        if (solid) addSolid(ctx, levelName, center, size, paint);
        else       addDecor(ctx, levelName, center, size, paint);
        center.y += direction * size.y;
        size.x *= shrink;
        size.z *= shrink;
    }
}

glm::vec3 addTaperedBeam(BuildContext& ctx, const std::string& name,
    const glm::vec3& start, int axis, float direction,
    glm::vec3 size, int count,
    float crossShrink, float lengthShrink,
    const Paint& paint, bool solid) {
    glm::vec3 end = start;
    for (int i = 0; i < count; ++i) {
        glm::vec3 center = end;
        center[axis] += direction * size[axis] * 0.5f;

        const std::string pieceName = name + " " + std::to_string(i + 1);
        if (solid) addSolid(ctx, pieceName, center, size, paint);
        else       addDecor(ctx, pieceName, center, size, paint);

        end[axis] += direction * size[axis];
        for (int k = 0; k < 3; ++k)
            size[k] *= (k == axis) ? lengthShrink : crossShrink;
    }

    return end;
}

std::size_t addTriangleSail(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, float width, float height,
    float thickness, const Paint& paint) {
    const std::size_t id = ctx.scene.addObject(name);
    const std::size_t part = addShapePart(ctx, id, ctx.geo.pyramid, name, paint);
    ctx.scene.object(id).instances[part].setTRS(
        baseCenter, glm::vec3(0.0f),
        glm::vec3(width * 0.65f, height, thickness * 0.55f));

    return id;
}

std::size_t addModel(BuildContext& ctx, const ModelSpec& spec) {
    Scene& scene = ctx.scene;
    std::size_t id = kNoObject;
    try {
        ObjLoader::loadInto(scene, ctx.textures, spec.path, true);
        id = scene.objectCount() - 1;
    }
    catch (const std::exception& e) {
        std::cerr << "Modello non caricato (" << spec.path << "): " << e.what() << '\n';
        return kNoObject;
    }

    Object& object = scene.object(id);
    object.name = spec.name;

    object.setTRS(glm::vec3(0.0f), spec.rotationDeg, glm::vec3(1.0f));
    AABB bounds = computeObjectBounds(scene, id);
    const float height = bounds.max.y - bounds.min.y;
    if (height < 1e-6f) {
        std::cerr << "Modello non valido (altezza nulla): " << spec.path << '\n';
        scene.removeObject(id);
        return kNoObject;
    }

    const float scale = spec.height / height;
    object.setTRS(glm::vec3(0.0f), spec.rotationDeg, glm::vec3(scale));

    bounds = computeObjectBounds(scene, id);
    const glm::vec3 center = 0.5f * (bounds.min + bounds.max);
    object.position = glm::vec3(spec.position.x - center.x,
        spec.position.y - bounds.min.y,
        spec.position.z - center.z);
    object.updateModelMatrix();

    if (spec.overrideSpecular) {
        for (Instance& part : object.instances) {
            part.material.specularColor = glm::vec3(spec.specular);
            part.material.shininess = spec.shininess;
        }
    }

    if (spec.solid) ctx.collisions.addBounds(scene, id);

    return id;
}

std::size_t addModelCopy(BuildContext& ctx, std::size_t sourceObject,
    const std::string& name, float x, float z, bool solid) {
    Scene& scene = ctx.scene;
    const std::size_t id = scene.duplicateObject(sourceObject);
    Object& copy = scene.object(id);
    copy.name = name;

    const AABB bounds = computeObjectBounds(scene, id);
    const glm::vec3 center = 0.5f * (bounds.min + bounds.max);
    copy.position.x += x - center.x;
    copy.position.z += z - center.z;
    copy.updateModelMatrix();

    if (solid) ctx.collisions.addBounds(scene, id);

    return id;
}
