#pragma once
#include "Scene.h"
#include "TextureLibrary.h"
#include "Collision.h"
#include <glm/glm.hpp>
#include <cstddef>
#include <memory>
#include <vector>

constexpr std::size_t kNoObject = static_cast<std::size_t>(-1);

struct Paint {
    glm::vec3 color{ 1.0f };
    float specular = 0.1f;
    float shininess = 8.0f;
    std::shared_ptr<Texture2D> texture;
    glm::vec2 tiling{ 1.0f };

    // Proprietà per superfici animate e dettagliate (es. Mare)
    std::shared_ptr<Texture2D> normalTexture;
    float normalStrength = 1.0f;
    glm::vec2 scroll{ 0.0f };
};

struct Materials {
    Paint deck;
    Paint wall;
    Paint hull;
    Paint castle;
    Paint crate;
    Paint sea;
    Paint woodDark;
    Paint woodLight;
    Paint brass;
    Paint sail;
};

struct SharedGeometry {
    std::size_t cube = 0;
    std::size_t cylinder = 0;
    std::size_t torus = 0;
    std::size_t sphere = 0;
    std::size_t pyramid = 0;
};

struct BuildContext {
    Scene& scene;
    TextureLibrary& textures;
    CollisionWorld& collisions;
    SharedGeometry geo;
};

struct Helm {
    std::size_t object = kNoObject;
    std::vector<std::size_t> bars;
    std::vector<std::size_t> handles;
    float angleDeg = 0.0f;
};

struct GaleoneState {
    Helm helm;
};

struct ModelSpec {
    const char* path;
    const char* name;
    glm::vec3 position;
    float height;
    glm::vec3 rotationDeg;
    bool solid;
    bool overrideSpecular;
    float specular;
    float shininess;
};
