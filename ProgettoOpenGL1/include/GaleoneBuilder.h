#pragma once
#include "GaleoneTypes.h"
#include <string>

std::size_t addShapePart(BuildContext& ctx, std::size_t objectId, std::size_t geometry,
    const std::string& name, const Paint& paint);

std::size_t addDecor(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size, const Paint& paint);

std::size_t addSolid(BuildContext& ctx, const std::string& name,
    const glm::vec3& center, const glm::vec3& size, const Paint& paint);

void addStepPyramid(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, const glm::vec3& baseSize,
    int levels, float shrink, const Paint& paint,
    float direction = 1.0f, bool solid = true);

glm::vec3 addTaperedBeam(BuildContext& ctx, const std::string& name,
    const glm::vec3& start, int axis, float direction,
    glm::vec3 size, int count,
    float crossShrink, float lengthShrink,
    const Paint& paint, bool solid);

std::size_t addTriangleSail(BuildContext& ctx, const std::string& name,
    const glm::vec3& baseCenter, float width, float height,
    float thickness, const Paint& paint);

std::size_t addModel(BuildContext& ctx, const ModelSpec& spec);

std::size_t addModelCopy(BuildContext& ctx, std::size_t sourceObject,
    const std::string& name, float x, float z, bool solid);
